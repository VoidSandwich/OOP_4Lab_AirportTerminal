#pragma once
#include <string>

class Passenger {
private:
    std::string fullName;
    std::string passportData; // формат "SSSS NNNNNN"
public:
    Passenger() = default;
    Passenger(const std::string& name, const std::string& passport);
    ~Passenger();

    std::string getFullName() const;
    std::string getPassportData() const;
};
