#include "Ticket.h"

Ticket::Ticket(const Passenger& p, const Tariff& t)
    : passenger(p), tariff(t) {
}

Ticket::~Ticket() {}

double Ticket::getPrice() const { return tariff.getPrice(); }
std::string Ticket::getPassengerPassport() const { return passenger.getPassportData(); }
std::string Ticket::getPassengerName() const { return passenger.getFullName(); }
std::string Ticket::getTariffInfo() const {
    return tariff.getDestination() + " (" + tariff.getClassString() + ")";
}
