#pragma once
#include <string>
using namespace std;

class Room {
private:
    int roomNumber;
    int placesCount;
    string apartmentClass;
    bool isAvailable;

    string arrivalDate;
    string departureDate;

public:
    Room(int number = 0, int places = 1,
        string roomClass = "", bool available = true);

    int getRoomNumber() const;
    int getPlacesCount() const;
    string getApartmentClass() const;
    bool checkAvailability() const;

    string getArrivalDate() const;
    string getDepartureDate() const;

    void setPlacesCount(int places);
    void setApartmentClass(string roomClass);
    void setAvailability(bool available);

    void setBookingDates(string arrival, string departure);
    bool checkAvailability(string arrival, string departure) const;

    void reserve();
    void reserve(string arrival, string departure);
};