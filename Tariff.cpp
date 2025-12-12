#include "Tariff.h"

Tariff::Tariff(const std::string& dest, double p, FlightClass fc)
    : destination(dest), price(p), fClass(fc) {
}

Tariff::~Tariff() {}

std::string Tariff::getDestination() const { return destination; }
double Tariff::getPrice() const { return price; }
FlightClass Tariff::getClass() const { return fClass; }

std::string Tariff::getClassString() const {
    switch (fClass) {
    case ECONOMY: return "Эконом";
    case BUSINESS: return "Бизнес";
    case FIRST: return "Первый";
    default: return "Неизвестно";
    }
}
