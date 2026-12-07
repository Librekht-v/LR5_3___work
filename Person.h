#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <vector>

using namespace std;

// абстрактный базовый класс для члена королевской семьи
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

    // чисто виртуальный метод получения роли в династии
    virtual string getRole() const = 0;

    // виртуальный метод формирования информации о человеке
    virtual string getInfo() const;
};

// класс короля, основателя династии
class King : public Person {
public:
    explicit King(string name);
    string getRole() const override;
};

// класс наследника, хранящий указатель на родителя
class Heir : public Person {
private:
    Person* parent;

public:
    Heir(string name, Person* parent);
    Person* getParent() const;
    string getRole() const override;
};

#endif
