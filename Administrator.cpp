#include "Administrator.h"
#include <iostream>
using namespace std;

Administrator::Administrator(int adminId, string name)
    : id(adminId), fullName(name) {
}

string Administrator::getFullName() const {
    return fullName;
}

void Administrator::setFullName(string name) {
    fullName = name;
}

void Administrator::viewApplications() {
    cout << "Администратор " << fullName << " просматривает заявки." << endl;
}

void Administrator::selectRoom() {
    cout << "Администратор " << fullName << " выбирает номер." << endl;
}