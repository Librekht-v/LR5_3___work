#include "Command.h"
#include <iostream>
#include <utility>

using namespace std;

BirthCommand::BirthCommand(ThroneInheritance& kingdom, string parentName, string childName)
    : kingdom(kingdom), parentName(std::move(parentName)), childName(std::move(childName)) {}

void BirthCommand::execute() {
    kingdom.birth(parentName, childName);
}

string BirthCommand::getDescription() const {
    return "birth(" + parentName + ", " + childName + ")";
}

DeathCommand::DeathCommand(ThroneInheritance& kingdom, string name)
    : kingdom(kingdom), name(std::move(name)) {}

void DeathCommand::execute() {
    kingdom.death(name);
}

string DeathCommand::getDescription() const {
    return "death(" + name + ")";
}

GetOrderCommand::GetOrderCommand(const ThroneInheritance& kingdom)
    : kingdom(kingdom) {}

void GetOrderCommand::execute() {
    result = kingdom.getInheritanceOrder();
}

string GetOrderCommand::getDescription() const {
    return "getInheritanceOrder()";
}

const vector<string>& GetOrderCommand::getResult() const {
    return result;
}

void CommandInvoker::executeCommand(unique_ptr<ICommand> command) {
    if (!command) {
        return;
    }
    // добавляем в историю только успешно выполненную команду
    command->execute();
    history.push_back(std::move(command));
}

void CommandInvoker::printHistory() const {
    if (history.empty()) {
        cout << "История команд пуста.\n";
        return;
    }
    cout << "История выполненных команд:\n";
    for (size_t i = 0; i < history.size(); ++i) {
        cout << "  " << (i + 1) << ". " << history[i]->getDescription() << "\n";
    }
}
