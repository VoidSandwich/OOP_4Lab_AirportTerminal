#pragma once
#include <string>
#include "Passenger.h"
#include "Tariff.h"

class Ticket {
private:
    Passenger passenger;
    Tariff tariff;
public:
    Ticket() = default;
    Ticket(const Passenger& p, const Tariff& t);
    ~Ticket();

    double getPrice() const;
    std::string getPassengerPassport() const;
    std::string getPassengerName() const;
    std::string getTariffInfo() const;
};
