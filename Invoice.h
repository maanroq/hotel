#pragma once
#include <string>
using namespace std;

class Invoice {
private:
    int id;
    double amount;
    string issueDate;
    bool isPaid;
    string paymentMethod;

public:
    Invoice(int invoiceId = 0, double invoiceAmount = 0.0,
        string date = "", bool paid = false,
        string method = "Не выбран");

    double getAmount() const;
    string getIssueDate() const;
    bool getPaymentStatus() const;
    string getPaymentMethod() const;

    void setAmount(double invoiceAmount);
    void setIssueDate(string date);
    void setPaymentMethod(string method);

    void generate();
    void markAsPaid();
};