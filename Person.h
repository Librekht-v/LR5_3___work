#ifndef PERSON_H
#define PERSON_H
#include <string>
#include <vector>
using namespace std;

//базовый класс для члена семьи
class Person {
protected:
    string name;
    bool alive;
    vector<Person*> children;
public:
    explicit Person(string name);
    virtual ~Person() = default;
    const string& getName() const;
    bool isAlive() const;
    void markDead();
    void addChild(Person* child);
    const vector<Person*>& getChildren() const;
    //роль в семье (король или наследник)
    virtual string getRole() const = 0;
    //строка с именем и статусом для вывода дерева
    virtual string getInfo() const;
};

//король с него начинается династия
class King : public Person {
public:
    explicit King(string name);
    string getRole() const override;
};

//наследник, дополнительно помним кто родитель
class Successor : public Person {
private:
    Person* parent;
public:
    Successor(string name, Person* parent);
    Person* getParent() const;
    string getRole() const override;
};

#endif
