#include "Functions.h"
#include "Passenger.h"
#include "Tariff.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <algorithm>

using std::string;
using std::cout;
using std::cin;
using std::endl;

string getStringInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        if (!std::getline(cin, input)) {
            cout << "Ошибка потока ввода." << endl;
            exit(1);
        }
        auto first = input.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            cout << "Ошибка: Ввод не может быть пустым. Попробуйте снова." << endl;
            continue;
        }
        auto last = input.find_last_not_of(" \t\r\n");
        string trimmed = input.substr(first, last - first + 1);
        if (!trimmed.empty()) return trimmed;
        cout << "Ошибка: Ввод не может быть пустым. Попробуйте снова." << endl;
    }
}

bool isLettersAndSpaces(const string& s) {
    for (unsigned char ch : s) {
        if (ch == ' ') continue;
        if (!isalpha(ch)) return false;
    }
    return true;
}

string getNameInput(const string& prompt) {
    while (true) {
        string s = getStringInput(prompt);
        if (isLettersAndSpaces(s)) return s;
        cout << "Ошибка: Используйте только буквы и пробелы. Попробуйте снова." << endl;
    }
}

bool isDigitsOnly(const string& s) {
    if (s.empty()) return false;
    for (unsigned char ch : s) {
        if (!isdigit(ch)) return false;
    }
    return true;
}

string getPassportSeries() {
    while (true) {
        string s = getStringInput("Введите серию паспорта (4 цифры): ");
        if (s.size() == 4 && isDigitsOnly(s)) return s;
        cout << "Ошибка: серия должна содержать ровно 4 цифры. Попробуйте снова." << endl;
    }
}

string getPassportNumber() {
    while (true) {
        string s = getStringInput("Введите номер паспорта (6 цифр): ");
        if (s.size() == 6 && isDigitsOnly(s)) return s;
        cout << "Ошибка: номер должен содержать ровно 6 цифр. Попробуйте снова." << endl;
    }
}

double getDoubleInput(const string& prompt, double minVal, double maxVal) {
    string line;
    double value;
    while (true) {
        cout << prompt;
        if (!std::getline(cin, line)) {
            cout << "Ошибка потока ввода." << endl;
            exit(1);
        }
        if (line.empty()) {
            cout << "Ошибка: Ввод не может быть пустым." << endl;
            continue;
        }
        try {
            size_t pos;
            value = std::stod(line, &pos);
            if (pos != line.length()) {
                cout << "Ошибка: Введите число (без лишних символов)." << endl;
                continue;
            }
            if (value < minVal) {
                cout << "Ошибка: Введите число не меньше " << minVal << "." << endl;
                continue;
            }
            if (value > maxVal) {
                cout << "Ошибка: Значение не должно превышать " << maxVal << "." << endl;
                continue;
            }
            return value;
        }
        catch (const std::invalid_argument&) {
            cout << "Ошибка: Ввод не является числом." << endl;
        }
        catch (const std::out_of_range&) {
            cout << "Ошибка: Число слишком большое или слишком маленькое." << endl;
        }
    }
}

int getIntInput(const string& prompt, int min, int max) {
    string line;
    int value;
    while (true) {
        cout << prompt;
        if (!std::getline(cin, line)) {
            cout << "Ошибка потока ввода." << endl;
            exit(1);
        }
        if (line.empty()) {
            cout << "Ошибка: Ввод не может быть пустым." << endl;
            continue;
        }
        try {
            size_t pos;
            value = std::stoi(line, &pos);
            if (pos != line.length()) {
                cout << "Ошибка: Введите целое число (без букв или дробей)." << endl;
                continue;
            }
            if (value >= min && value <= max) return value;
            cout << "Ошибка: Введите число от " << min << " до " << max << "." << endl;
        }
        catch (const std::invalid_argument&) {
            cout << "Ошибка: Ввод не является числом." << endl;
        }
        catch (const std::out_of_range&) {
            cout << "Ошибка: Число слишком большое или слишком маленькое." << endl;
        }
    }
}

void showTariffs(TicketOffice* office) {
    cout << "\n--- Доступные тарифы ---" << endl;
    const std::vector<Tariff>& tariffs = office->getTariffs();
    if (tariffs.empty()) {
        cout << "Тарифы еще не добавлены." << endl;
        return;
    }
    for (size_t i = 0; i < tariffs.size(); ++i) {
        cout << i + 1 << ". Направление: " << tariffs[i].getDestination()
            << " (Класс: " << tariffs[i].getClassString() << ")"
            << " - Цена: " << TicketOffice::formatPrice(tariffs[i].getPrice()) << endl;
    }
}

void handleAddTariff(TicketOffice* office) {
    cout << "\n--- Добавление нового тарифа ---" << endl;
    string dest;
    while (true) {
        dest = getStringInput("Введите направление (только буквы и пробелы): ");
        if (isLettersAndSpaces(dest)) break;
        cout << "Ошибка: направление может содержать только буквы и пробелы. Попробуйте снова." << endl;
    }

    double price = getDoubleInput("Введите цену (max: 2000000): ", 1.0, 2000000.0);

    int classChoice = getIntInput("Выберите класс (1-Эконом, 2-Бизнес, 3-Первый): ", 1, 3);

    Tariff newTariff(dest, price, static_cast<FlightClass>(classChoice));
    office->addTariff(newTariff);

    cout << "Тариф успешно добавлен!" << endl;
}

void handleRemoveTariff(TicketOffice* office) {
    cout << "\n--- Удаление тарифа ---" << endl;
    const std::vector<Tariff>& tariffs = office->getTariffs();
    if (tariffs.empty()) {
        cout << "Нет тарифов для удаления." << endl;
        return;
    }
    showTariffs(office);
    int tariffCount = static_cast<int>(tariffs.size());
    int tariffChoice = getIntInput("Выберите номер тарифа для удаления: ", 1, tariffCount);
    if (office->removeTariff(tariffChoice - 1)) cout << "Тариф успешно удален!" << endl;
    else cout << "Ошибка при удалении тарифа." << endl;
}

void handleSellTicket(TicketOffice* office) {
    cout << "\n--- Продажа билета ---" << endl;
    if (office->getTariffs().empty()) {
        cout << "Ошибка: Нельзя продать билет, нет доступных тарифов." << endl;
        return;
    }
    showTariffs(office);
    int tariffCount = static_cast<int>(office->getTariffs().size());
    int tariffChoice = getIntInput("Выберите номер тарифа: ", 1, tariffCount);

    cout << "\nВведите данные пассажира:" << endl;
    string name = getNameInput("ФИО: ");
    string series = getPassportSeries();
    string number = getPassportNumber();
    string passportCombined = series + " " + number;

    Passenger newPassenger(name, passportCombined);
    if (office->sellTicket(newPassenger, tariffChoice - 1)) {
        cout << "Билет успешно продан!" << endl;
    }
    else {
        cout << "Ошибка при продаже билета (неверный тариф)." << endl;
    }
}

void handlePassengerTotal(TicketOffice* office) {
    cout << "\n--- Расчет стоимости для пассажира ---" << endl;
    cout << "Введите паспорт для поиска (формат: серия и номер):" << endl;
    string series = getPassportSeries();
    string number = getPassportNumber();
    string passportCombined = series + " " + number;

    double total = office->calculateTotalForPassenger(passportCombined);
    if (total > 0.0) {
        cout << "Общая стоимость билета для паспорта " << passportCombined << ": " << TicketOffice::formatPrice(total) << endl;
    }
    else {
        cout << "Пассажир с такими паспортными данными не найден или не покупал билеты." << endl;
    }
}

void handleTotalRevenue(TicketOffice* office) {
    cout << "\n--- Общая выручка кассы ---" << endl;
    double total = office->calculateTotalRevenue();
    cout << "Общая стоимость всех проданных билетов: " << TicketOffice::formatPrice(total) << endl;
}

void showMenu() {
    cout << "\n========= Меню Кассы Аэропорта =========\n";
    cout << "1. Показать доступные тарифы\n";   
    cout << "2. Добавить новый тариф\n";
    cout << "3. Удалить тариф\n";
    cout << "4. Зарегистрировать продажу билета\n";
    cout << "5. Показать билеты пассажира (по паспорту)\n";
    cout << "6. Показать общую выручку кассы\n";
    cout << "7. Показать все проданные билеты\n";
    cout << "0. Выход\n";
    cout << "=======================================\n";
}
