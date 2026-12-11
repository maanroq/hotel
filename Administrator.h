#pragma once
#include <string>
using namespace std;

class Administrator {
private:
    int id;
    string fullName;

public:
    Administrator(int adminId = 0, string name = "");

    string getFullName() const;
    void setFullName(string name);

    void viewApplications();
    void selectRoom();
};