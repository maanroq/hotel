#include "Application.h"
#include <iostream>
using namespace std;

Application::Application(int applicationId, int places,
    string appClass, string duration)
    : id(applicationId), placesCount(places),
    apartmentClass(appClass), stayDuration(duration) {
}

int Application::getPlacesCount() const {
    return placesCount;
}

string Application::getApartmentClass() const {
    return apartmentClass;
}

string Application::getStayDuration() const {
    return stayDuration;
}

void Application::setPlacesCount(int places) {
    placesCount = places;
}

void Application::setApartmentClass(string appClass) {
    apartmentClass = appClass;
}

void Application::setStayDuration(string duration) {
    stayDuration = duration;
}

void Application::create() {
    cout << "Заявка создана." << endl;
}

void Application::submit() {
    cout << "Заявка отправлена администратору." << endl;
}