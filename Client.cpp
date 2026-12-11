#include "Client.h"
#include <iostream>
using namespace std;

Client::Client(int clientId, string name, string clientPhone)
    : id(clientId), fullName(name), phone(clientPhone) {
}

string Client::getFullName() const {
    return fullName;
}

string Client::getPhone() const {
    return phone;
}

void Client::setFullName(string name) {
    fullName = name;
}

void Client::setPhone(string clientPhone) {
    phone = clientPhone;
}

void Client::createApplication() {
    cout << "Клиент " << fullName << " создал заявку." << endl;
}
void Client::payInvoice() {
    cout << "Клиент " << fullName << " оплатил счет." << endl;
}