#include "TicketOffice.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

TicketOffice* TicketOffice::instance = nullptr;

TicketOffice::TicketOffice() {}
TicketOffice::~TicketOffice() {}

TicketOffice* TicketOffice::getInstance() {
    if (instance == nullptr) instance = new TicketOffice();
    return instance;
}

void TicketOffice::cleanup() {
    delete instance;
    instance = nullptr;
}

void TicketOffice::addTariff(const Tariff& t) {
    tariffs.push_back(t);
}

bool TicketOffice::removeTariff(int index) {
    if (index < 0 || index >= static_cast<int>(tariffs.size())) return false;
    tariffs.erase(tariffs.begin() + index);
    return true;
}

const std::vector<Tariff>& TicketOffice::getTariffs() const { return tariffs; }

bool TicketOffice::sellTicket(const Passenger& p, int tariffIndex) {
    if (tariffIndex < 0 || tariffIndex >= static_cast<int>(tariffs.size())) return false;
    Ticket newTicket(p, tariffs[tariffIndex]);
    soldTickets.push_back(newTicket);
    return true;
}

double TicketOffice::calculateTotalForPassenger(const std::string& passport) const {
    double total = 0.0;
    for (const auto& t : soldTickets) {
        if (t.getPassengerPassport() == passport) total += t.getPrice();
    }
    return total;
}

double TicketOffice::calculateTotalRevenue() const {
    double total = 0.0;
    for (const auto& t : soldTickets) total += t.getPrice();
    return total;
}

void TicketOffice::showSoldTickets() const {
    std::cout << "\n--- Проданные билеты ---" << std::endl;
    if (soldTickets.empty()) {
        std::cout << "Билеты еще не проданы." << std::endl;
        return;
    }
    for (size_t i = 0; i < soldTickets.size(); ++i) {
        std::cout << i + 1 << ". " << soldTickets[i].getPassengerName()
            << " (Паспорт: " << soldTickets[i].getPassengerPassport() << ")"
            << " -> " << soldTickets[i].getTariffInfo()
            << " [Цена: " << formatPrice(soldTickets[i].getPrice()) << "]" << std::endl;
    }
}

std::string TicketOffice::formatPrice(double p) {
    std::ostringstream oss;
    double intpart;
    if (std::modf(p, &intpart) == 0.0) {
        oss << static_cast<long long>(intpart);
    }
    else {
        oss << std::fixed << std::setprecision(2) << p;
    }
    return oss.str();
}
