#pragma once
#include <string>

class Reservation {
private:
    int id;
    std::string guestName;
    int guestCount;
    int hour;       // година початку (0-23)
    int tableId;
    bool arrived;

public:
    Reservation(int id, const std::string& guestName, int guestCount,
                int hour, int tableId);

    int getId() const;
    std::string getGuestName() const;
    int getGuestCount() const;
    int getHour() const;
    int getTableId() const;
    bool hasArrived() const;

    void markArrived();
};