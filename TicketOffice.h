#pragma once
#include <vector>
#include <string>
#include "Tariff.h"
#include "Ticket.h"

class TicketOffice {
private:
    static TicketOffice* instance;
    std::vector<Tariff> tariffs;
    std::vector<Ticket> soldTickets;

    TicketOffice();
public:
    TicketOffice(const TicketOffice&) = delete;
    TicketOffice& operator=(const TicketOffice&) = delete;
    ~TicketOffice();

    static TicketOffice* getInstance();
    static void cleanup();

    void addTariff(const Tariff& t);
    bool removeTariff(int index);
    const std::vector<Tariff>& getTariffs() const;

    bool sellTicket(const Passenger& p, int tariffIndex);
    double calculateTotalForPassenger(const std::string& passport) const;
    double calculateTotalRevenue() const;

    void showSoldTickets() const;

    // статическая утилитная функция форматирования цены (используется и вне класса)
    static std::string formatPrice(double p);
};
