#ifndef THRONE_INHERITANCE_H
#define THRONE_INHERITANCE_H
#include "Person.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

//само королевство, хранит всех людей и строит порядок наследования
class ThroneInheritance {
private:
    Person* king;
    unordered_map<string, unique_ptr<Person>> people;
    //проверяем имя по условию: 1..15 маленьких английских букв
    static bool isValidName(const string& name);
    //обходим дерево в глубину (аналог Successor из задания)
    void collectOrder(const Person* current, vector<string>& order) const;
    //печатаем дерево с отступами
    void printSubtree(const Person* current, int depth) const;
public:
    explicit ThroneInheritance(string kingName);
    void birth(string parentName, string childName);
    void death(string name);
    vector<string> getInheritanceOrder() const;
    void printTree() const;
};

#endif
