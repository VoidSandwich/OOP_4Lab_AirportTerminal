#pragma once
#include <string>

enum FlightClass {
    ECONOMY = 1,
    BUSINESS,
    FIRST
};

class Tariff {
private:
    std::string destination;
    double price;
    FlightClass fClass;
public:
    Tariff() = default;
    Tariff(const std::string& dest, double p, FlightClass fc);
    ~Tariff();

    std::string getDestination() const;
    double getPrice() const;
    FlightClass getClass() const;
    std::string getClassString() const;
};
