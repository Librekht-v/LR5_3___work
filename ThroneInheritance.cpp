#include "ThroneInheritance.h"
#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

bool ThroneInheritance::isValidName(const string& name) {
    if (name.empty() || name.size() > 15) {
        return false;
    }
    for (char c : name) {
        if (c < 'a' || c > 'z') {
            return false;
        }
    }
    return true;
}
void ThroneInheritance::collectOrder(const Person* current, vector<string>& order) const {
    if (!current) {
        return;
    }
    if (current->isAlive()) {
        order.push_back(current->getName());
    }
    //идем по детям в том порядке, как они рождались
    for (const Person* child : current->getChildren()) {
        collectOrder(child, order);
    }
}
void ThroneInheritance::printSubtree(const Person* current, int depth) const {
    if (!current) {
        return;
    }
    for (int i = 0; i < depth; ++i) {
        cout << "  ";
    }
    cout << "- " << current->getInfo() << "\n";
    for (const Person* child : current->getChildren()) {
        printSubtree(child, depth + 1);
    }
}
ThroneInheritance::ThroneInheritance(string kingName) : king(nullptr) {
    if (!isValidName(kingName)) {
        throw invalid_argument("некорректное имя короля: нужны 1..15 строчных латинских букв");
    }
    unique_ptr<Person> root = make_unique<King>(std::move(kingName));
    king = root.get();
    people[king->getName()] = std::move(root);
}
void ThroneInheritance::birth(string parentName, string childName) {
    if (!isValidName(childName)) {
        throw invalid_argument("некорректное имя ребенка: нужны 1..15 строчных латинских букв");
    }
    auto parentIt = people.find(parentName);
    if (parentIt == people.end()) {
        throw invalid_argument("родитель с таким именем не найден: " + parentName);
    }
    if (!parentIt->second->isAlive()) {
        throw invalid_argument("умерший человек не может завести ребенка: " + parentName);
    }
    if (people.find(childName) != people.end()) {
        throw invalid_argument("человек с таким именем уже существует: " + childName);
    }
    Person* parentPtr = parentIt->second.get();
    unique_ptr<Person> child = make_unique<Successor>(std::move(childName), parentPtr);
    Person* childPtr = child.get();
    //добавляем в конец, чтобы сохранялось старшинство детей
    parentPtr->addChild(childPtr);
    people[childPtr->getName()] = std::move(child);
}
void ThroneInheritance::death(string name) {
    auto it = people.find(name);
    if (it == people.end()) {
        throw invalid_argument("член семьи с таким именем не найден: " + name);
    }
    it->second->markDead();
}
vector<string> ThroneInheritance::getInheritanceOrder() const {
    vector<string> order;
    collectOrder(king, order);
    return order;
}
void ThroneInheritance::printTree() const {
    cout << "Дерево династии:\n";
    printSubtree(king, 0);
}
