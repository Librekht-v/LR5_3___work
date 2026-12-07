#include "Command.h"
#include "ThroneInheritance.h"
#include <cassert>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// вывод списка порядка наследования в формате из методички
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

// демонстрация примера из методички через паттерн команда
void runManualDemo() {
    cout << "\n=== Пример из методички (вариант 13: Королевство) ===\n";
    ThroneInheritance t("king");
    CommandInvoker invoker;

    invoker.executeCommand(make_unique<BirthCommand>(t, "king", "andy"));
    invoker.executeCommand(make_unique<BirthCommand>(t, "king", "bob"));
    invoker.executeCommand(make_unique<BirthCommand>(t, "king", "catherine"));
    invoker.executeCommand(make_unique<BirthCommand>(t, "andy", "matthew"));
    invoker.executeCommand(make_unique<BirthCommand>(t, "bob", "alex"));
    invoker.executeCommand(make_unique<BirthCommand>(t, "bob", "asha"));

    auto orderBefore = make_unique<GetOrderCommand>(t);
    const GetOrderCommand* orderBeforePtr = orderBefore.get();
    invoker.executeCommand(std::move(orderBefore));
    cout << "Порядок наследования до смерти bob:\n";
    printOrder(orderBeforePtr->getResult());

    invoker.executeCommand(make_unique<DeathCommand>(t, "bob"));

    auto orderAfter = make_unique<GetOrderCommand>(t);
    const GetOrderCommand* orderAfterPtr = orderAfter.get();
    invoker.executeCommand(std::move(orderAfter));
    cout << "Порядок наследования после death(\"bob\"):\n";
    printOrder(orderAfterPtr->getResult());

    cout << "\n";
    t.printTree();
    cout << "\n";
    invoker.printHistory();
}

// вспомогательная функция проверки выброса исключения invalid_argument
template <typename Func>
void assertThrowsInvalidArg(Func fn) {
    bool thrown = false;
    try {
        fn();
    } catch (const invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
}

// встроенные модульные проверки алгоритма и ограничений
void runSelfTests() {
    // тест 1: сценарий из методички
    {
        ThroneInheritance t("king");
        t.birth("king", "andy");
        t.birth("king", "bob");
        t.birth("king", "catherine");
        t.birth("andy", "matthew");
        t.birth("bob", "alex");
        t.birth("bob", "asha");

        vector<string> expected1 = {"king", "andy", "matthew", "bob", "alex", "asha", "catherine"};
        assert(t.getInheritanceOrder() == expected1);

        t.death("bob");
        vector<string> expected2 = {"king", "andy", "matthew", "alex", "asha", "catherine"};
        assert(t.getInheritanceOrder() == expected2);
    }

    // тест 2: смерть короля не нарушает порядок среди наследников
    {
        ThroneInheritance t("arthur");
        t.birth("arthur", "alice");
        t.birth("arthur", "bob");
        t.birth("alice", "jack");
        t.death("arthur");

        vector<string> expected = {"alice", "jack", "bob"};
        assert(t.getInheritanceOrder() == expected);
    }

    // тест 3: мертвый промежуточный родитель все равно передает линию своим детям
    {
        ThroneInheritance t("king");
        t.birth("king", "first");
        t.birth("king", "second");
        t.death("first");
        t.birth("first", "grandchild");

        vector<string> expected = {"king", "grandchild", "second"};
        assert(t.getInheritanceOrder() == expected);
    }

    // тест 4: если все члены семьи умерли, порядок наследования пуст
    {
        ThroneInheritance t("king");
        t.birth("king", "heir");
        t.death("king");
        t.death("heir");
        assert(t.getInheritanceOrder().empty());
    }

    // тест 5: проверка ограничений входных данных
    assertThrowsInvalidArg([]() { ThroneInheritance(""); });
    assertThrowsInvalidArg([]() { ThroneInheritance("abcdefghijklmnop"); });
    assertThrowsInvalidArg([]() { ThroneInheritance("King1"); });
    assertThrowsInvalidArg([]() {
        ThroneInheritance t("king");
        t.birth("king", "king");
    });
    assertThrowsInvalidArg([]() {
        ThroneInheritance t("king");
        t.birth("unknown", "andy");
    });
    assertThrowsInvalidArg([]() {
        ThroneInheritance t("king");
        t.death("unknown");
    });

    cout << "Все встроенные тесты пройдены успешно!\n";
}

// безопасное чтение целого пункта меню из стандартного ввода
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

// интерактивный консольный режим работы с королевством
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
        cout << "1. Рождение ребенка (birth)\n";
        cout << "2. Смерть члена семьи (death)\n";
        cout << "3. Показать порядок наследования (getInheritanceOrder)\n";
        cout << "4. Показать дерево династии\n";
        cout << "5. Показать историю команд\n";
        cout << "0. Назад в главное меню\n";
        cout << "Выберите действие: ";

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

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--test") {
            runSelfTests();
            return 0;
        }
        if (arg == "--demo") {
            runManualDemo();
            return 0;
        }
    }

    while (true) {
        cout << "\n=== Лабораторная работа №5 (Вариант 13: Королевство) ===\n";
        cout << "1. Запустить пример из методички\n";
        cout << "2. Интерактивный режим (свое королевство)\n";
        cout << "3. Запустить встроенные тесты\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт: ";

        int choice = -1;
        if (!readMenuChoice(choice)) {
            break;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            runManualDemo();
        } else if (choice == 2) {
            runInteractiveMode();
        } else if (choice == 3) {
            runSelfTests();
        } else {
            cout << "Неверный пункт меню, попробуйте снова.\n";
        }
    }

    return 0;
}
