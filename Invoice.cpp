#include "Invoice.h"
#include <iostream>
using namespace std;

Invoice::Invoice(int invoiceId, double invoiceAmount,
    string date, bool paid, string method)
    : id(invoiceId),
    amount(invoiceAmount),
    issueDate(date),
    isPaid(paid),
    paymentMethod(method) {
}

double Invoice::getAmount() const {
    return amount;
}

string Invoice::getIssueDate() const {
    return issueDate;
}

bool Invoice::getPaymentStatus() const {
    return isPaid;
}

string Invoice::getPaymentMethod() const {
    return paymentMethod;
}

void Invoice::setAmount(double invoiceAmount) {
    amount = invoiceAmount;
}

void Invoice::setIssueDate(string date) {
    issueDate = date;
}

void Invoice::setPaymentMethod(string method) {
    paymentMethod = method;
}

void Invoice::generate() {
    cout << "\n========== СЧЕТ ==========\n";
    cout << "Номер счета: " << id << endl;
    cout << "Дата выставления: " << issueDate << endl;
    cout << "Сумма: " << amount << " BYN" << endl;
    cout << "Способ оплаты: " << paymentMethod << endl;

    if (isPaid)
        cout << "Статус: Оплачен\n";
    else
        cout << "Статус: Не оплачен\n";

    cout << "==========================\n";
}

void Invoice::markAsPaid() {
    isPaid = true;
    cout << "Счет оплачен." << endl;
}