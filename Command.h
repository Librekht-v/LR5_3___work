#ifndef COMMAND_H
#define COMMAND_H

#include "ThroneInheritance.h"
#include <memory>
#include <string>
#include <vector>

using namespace std;

// интерфейс команды в паттерне команда
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual string getDescription() const = 0;
};

// команда регистрации рождения ребенка
class BirthCommand : public ICommand {
private:
    ThroneInheritance& kingdom;
    string parentName;
    string childName;

public:
    BirthCommand(ThroneInheritance& kingdom, string parentName, string childName);
    void execute() override;
    string getDescription() const override;
};

// команда регистрации смерти члена семьи
class DeathCommand : public ICommand {
private:
    ThroneInheritance& kingdom;
    string name;

public:
    DeathCommand(ThroneInheritance& kingdom, string name);
    void execute() override;
    string getDescription() const override;
};

// команда получения текущего порядка наследования
class GetOrderCommand : public ICommand {
private:
    const ThroneInheritance& kingdom;
    vector<string> result;

public:
    explicit GetOrderCommand(const ThroneInheritance& kingdom);
    void execute() override;
    string getDescription() const override;
    const vector<string>& getResult() const;
};

// инициатор команд, сохраняющий историю выполненных операций
class CommandInvoker {
private:
    vector<unique_ptr<ICommand>> history;

public:
    void executeCommand(unique_ptr<ICommand> command);
    void printHistory() const;
};

#endif
