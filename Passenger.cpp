#include "Passenger.h"

Passenger::Passenger(const std::string& name, const std::string& passport)
    : fullName(name), passportData(passport) {
}

Passenger::~Passenger() {}

std::string Passenger::getFullName() const { return fullName; }
std::string Passenger::getPassportData() const { return passportData; }
