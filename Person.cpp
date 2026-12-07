#include "Person.h"
#include <utility>
using namespace std;

Person::Person(string name) : name(std::move(name)), alive(true) {}
const string& Person::getName() const {
    return name;
}
bool Person::isAlive() const {
    return alive;
}
void Person::markDead() {
    alive = false;
}
void Person::addChild(Person* child) {
    children.push_back(child);
}
const vector<Person*>& Person::getChildren() const {
    return children;
}
string Person::getInfo() const {
    return getRole() + " " + name + (alive ? " [жив]" : " [мертв]");
}
King::King(string name) : Person(std::move(name)) {}
string King::getRole() const {
    return "Король";
}
Successor::Successor(string name, Person* parent) : Person(std::move(name)), parent(parent) {}
Person* Successor::getParent() const {
    return parent;
}
string Successor::getRole() const {
    return "Наследник";
}
