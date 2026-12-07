#include "Command.h"
#include "ThroneInheritance.h"
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

//выводим список как в примере из методички
void printOrder(const vector<string>& order) {
    cout << "[";
    for (size_t i = 0; i < order.size(); ++i) {
        cout << "\"" << order[i] << "\"";
        if (i + 1 < order.size()) {
            cout << ", ";
        }
    }
    cout << "]\n";
}

//аккуратно читаем пункт меню, чтобы при кривом вводе все не зависло
bool readMenuChoice(int& choice) {
    if (!(cin >> choice)) {
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = -1;
        return true;
    }
    return true;
}

//режим песочницы )
void runInteractiveMode() {
    string kingName;
    unique_ptr<ThroneInheritance> kingdom;
    while (!kingdom) {
        cout << "\nВведите имя короля (1..15 строчных латинских букв): "; 
        if (!(cin >> kingName)) {
            return;
        }
        try {
            kingdom = make_unique<ThroneInheritance>(kingName);
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }
    CommandInvoker invoker;
    while (true) {
        cout << "\n--- Управление королевством ---\n";
        cout << "1. Рождение ребенка\n";
        cout << "2. Смерть члена семьи\n";
        cout << "3. Показать порядок наследования\n";
        cout << "4. Показать дерево династии\n";
        cout << "5. Показать историю команд\n";
        cout << "0. Назад\n";
        cout << "Введите номер команды: ";
        int choice = -1;
        if (!readMenuChoice(choice)) {
            return;
        }
        if (choice == 0) {
            return;
        }
        try {
            if (choice == 1) {
                string parentName;
                string childName;
                cout << "Имя родителя: ";
                if (!(cin >> parentName)) {
                    return;
                }
                cout << "Имя ребенка: ";
                if (!(cin >> childName)) {
                    return;
                }
                invoker.executeCommand(make_unique<BirthCommand>(*kingdom, parentName, childName));
                cout << "Ребенок добавлен в династию.\n";
            } else if (choice == 2) {
                string name;
                cout << "Имя умершего: ";
                if (!(cin >> name)) {
                    return;
                }
                invoker.executeCommand(make_unique<DeathCommand>(*kingdom, name));
                cout << "Отметка о смерти сохранена.\n";
            } else if (choice == 3) {
                auto cmd = make_unique<GetOrderCommand>(*kingdom);
                const GetOrderCommand* cmdPtr = cmd.get();
                invoker.executeCommand(std::move(cmd));
                cout << "Текущий порядок наследования:\n";
                printOrder(cmdPtr->getResult());
            } else if (choice == 4) {
                kingdom->printTree();
            } else if (choice == 5) {
                invoker.printHistory();
            } else {
                cout << "Неизвестный пункт меню.\n";
            }
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

int main() {
    while (true) { //swords :)
        cout << "\n o==[]:::::::::::::> ⛨KINGDOM⛨ <:::::::::::::[]==o\n";
        cout << "1. Режим песочницы (свое королевство)\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт: ";
        int choice = -1;
        if (!readMenuChoice(choice)) {
            break;
        }
        if (choice == 0) {
            break;
        } else if (choice == 1) {
            runInteractiveMode();
        } else {
            cout << "Неверный пункт меню, попробуйте снова.\n";
        }
    }
    return 0;
}
