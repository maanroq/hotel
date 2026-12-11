#pragma once
#include <string>

using namespace std;

class Client {
private:
    int id;
    string fullName;
    string phone;

public:
    Client(int clientId = 0, string name = "", string clientPhone = "");

    string getFullName() const;
    string getPhone() const;

    void setFullName(string name);
    void setPhone(string clientPhone);

    void createApplication();
    void payInvoice();
};