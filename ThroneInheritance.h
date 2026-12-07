#ifndef THRONE_INHERITANCE_H
#define THRONE_INHERITANCE_H

#include "Person.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// класс королевства, управляющий деревом наследования престола
class ThroneInheritance {
private:
    Person* king;
    unordered_map<string, unique_ptr<Person>> people;

    // проверка ограничений имени: длина от 1 до 15, только строчные латинские буквы
    static bool isValidName(const string& name);

    // рекурсивный прямой обход дерева для построения порядка наследования
    void collectOrder(const Person* current, vector<string>& order) const;

    // рекурсивный вывод поддерева семьи с отступами
    void printSubtree(const Person* current, int depth) const;

public:
    explicit ThroneInheritance(string kingName);

    void birth(string parentName, string childName);
    void death(string name);
    vector<string> getInheritanceOrder() const;
    void printTree() const;
};

#endif
