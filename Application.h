#pragma once
#include <string>
using namespace std;

class Application {
private:
    int id;
    int placesCount;
    string apartmentClass;
    string stayDuration;

public:
    Application(int applicationId = 0, int places = 1,
        string appClass = "", string duration = "");

    int getPlacesCount() const;
    string getApartmentClass() const;
    string getStayDuration() const;

    void setPlacesCount(int places);
    void setApartmentClass(string appClass);
    void setStayDuration(string duration);

    void create();
    void submit();
};