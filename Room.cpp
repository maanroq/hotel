#include "Room.h"
#include <iostream>
using namespace std;

Room::Room(int number, int places, string roomClass, bool available)
    : roomNumber(number),
    placesCount(places),
    apartmentClass(roomClass),
    isAvailable(available),
    arrivalDate(""),
    departureDate("") {
}

int Room::getRoomNumber() const {
    return roomNumber;
}

int Room::getPlacesCount() const {
    return placesCount;
}

string Room::getApartmentClass() const {
    return apartmentClass;
}

bool Room::checkAvailability() const {
    return isAvailable;
}

string Room::getArrivalDate() const {
    return arrivalDate;
}

string Room::getDepartureDate() const {
    return departureDate;
}

void Room::setPlacesCount(int places) {
    placesCount = places;
}

void Room::setApartmentClass(string roomClass) {
    apartmentClass = roomClass;
}

void Room::setAvailability(bool available) {
    isAvailable = available;

    if (available) {
        arrivalDate = "";
        departureDate = "";
    }
}

void Room::setBookingDates(string arrival, string departure) {
    arrivalDate = arrival;
    departureDate = departure;
    isAvailable = false;
}

bool Room::checkAvailability(string arrival, string departure) const {
    if (isAvailable) {
        return true;
    }

    auto convertDate = [](string date) {
        int day = stoi(date.substr(0, 2));
        int month = stoi(date.substr(3, 2));
        int year = stoi(date.substr(6, 4));

        return year * 10000 + month * 100 + day;
        };

    int newArrival = convertDate(arrival);
    int newDeparture = convertDate(departure);

    int oldArrival = convertDate(arrivalDate);
    int oldDeparture = convertDate(departureDate);

    return newDeparture <= oldArrival ||
        newArrival >= oldDeparture;
}

void Room::reserve() {
    if (isAvailable) {
        isAvailable = false;
        cout << "Номер " << roomNumber
            << " забронирован." << endl;
    }
    else {
        cout << "Номер уже занят." << endl;
    }
}

void Room::reserve(string arrival, string departure) {
    if (checkAvailability(arrival, departure)) {
        setBookingDates(arrival, departure);

        cout << "Номер " << roomNumber
            << " забронирован с " << arrival
            << " по " << departure << "." << endl;
    }
    else {
        cout << "Номер " << roomNumber
            << " занят на указанные даты." << endl;
    }
}