#include <iostream>
#include <clocale>
#ifdef _WIN32
#include <Windows.h>
#endif

#include "TicketOffice.h"
#include "Tariff.h"
#include "Functions.h"

int main() {
    setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif

    TicketOffice* office = TicketOffice::getInstance();

    // Примеры тарифов
    office->addTariff(Tariff("Москва", 15000.0, ECONOMY));
    office->addTariff(Tariff("Токио", 75000.0, BUSINESS));
    office->addTariff(Tariff("Париж", 45000.0, FIRST));

    int choice;
    do {
        showMenu();
        choice = getIntInput("Ваш выбор: ", 0, 7);
        switch (choice) {
        case 1:
            showTariffs(office);
            break;
        case 2:
            handleAddTariff(office);
            break;
        case 3:
            handleRemoveTariff(office);
            break;
        case 4:
            handleSellTicket(office);
            break;
        case 5:
            handlePassengerTotal(office);
            break;
        case 6:
            handleTotalRevenue(office);
            break;
        case 7:
            office->showSoldTickets();
            break;
        case 0:
            std::cout << "Завершение работы." << std::endl;
            break;
        default:
            break;
        }
    } while (choice != 0);

    TicketOffice::cleanup();
    return 0;
}
