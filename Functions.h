#pragma once
#include <string>
#include "TicketOffice.h"

// Ввод/валидация
std::string getStringInput(const std::string& prompt);
bool isLettersAndSpaces(const std::string& s);
std::string getNameInput(const std::string& prompt);
bool isDigitsOnly(const std::string& s);
std::string getPassportSeries();
std::string getPassportNumber();
double getDoubleInput(const std::string& prompt, double minVal = 0.000001, double maxVal = 1e18);
int getIntInput(const std::string& prompt, int min, int max);

// Меню/обработчики
void showTariffs(TicketOffice* office);
void handleAddTariff(TicketOffice* office);
void handleRemoveTariff(TicketOffice* office);
void handleSellTicket(TicketOffice* office);
void handlePassengerTotal(TicketOffice* office);
void handleTotalRevenue(TicketOffice* office);
void showMenu();
