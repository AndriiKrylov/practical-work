#include "Reservation.h"

Reservation::Reservation(int id, const std::string& guestName, int guestCount,
                         int hour, int tableId)
    : id(id), guestName(guestName), guestCount(guestCount),
      hour(hour), tableId(tableId), arrived(false) {}

int Reservation::getId() const { return id; }
std::string Reservation::getGuestName() const { return guestName; }
int Reservation::getGuestCount() const { return guestCount; }
int Reservation::getHour() const { return hour; }
int Reservation::getTableId() const { return tableId; }
bool Reservation::hasArrived() const { return arrived; }

void Reservation::markArrived() { arrived = true; }