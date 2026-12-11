#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <clocale>
#include <cstdlib>
#include "Client.h"
#include "Administrator.h"
#include "Application.h"
#include "Room.h"
#include "Invoice.h"

using namespace std;

bool isValidDate(string date) {
    if (date.length() != 10 ||
        date[2] != '-' || date[5] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5)
            continue;

        if (date[i] < '0' || date[i] > '9')
            return false;
    }

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (month < 1 || month > 12 || year < 1)
        return false;

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if ((year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0)) {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

int dateToNumber(string date) {
    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    return year * 10000 + month * 100 + day;
}

string calculateDepartureDate(string arrival, int days) {
    int day = stoi(arrival.substr(0, 2));
    int month = stoi(arrival.substr(3, 2));
    int year = stoi(arrival.substr(6, 4));

    day += days;

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    while (true) {
        if (month == 2 &&
            ((year % 400 == 0) ||
                (year % 4 == 0 && year % 100 != 0))) {
            if (day <= 29)
                break;
            day -= 29;
        }
        else {
            if (day <= daysInMonth[month - 1])
                break;
            day -= daysInMonth[month - 1];
        }

        month++;

        if (month > 12) {
            month = 1;
            year++;
        }
    }

    string result = "";

    if (day < 10)
        result += "0";

    result += to_string(day) + "-";

    if (month < 10)
        result += "0";

    result += to_string(month) + "-";
    result += to_string(year);

    return result;
}

int main() {
    system("chcp 1251 > nul");
    setlocale(LC_ALL, "Russian");

    Client client;
    Administrator admin(1, "Администратор");

    vector<Application> applications;
    vector<Client> clients;

    vector<string> arrivalDates;
    vector<string> departureDates;

    vector<Room> rooms = {
        Room(101, 1, "Стандарт", true),
        Room(102, 2, "Стандарт", true),
        Room(103, 3, "Стандарт", true),

        Room(201, 1, "Люкс", true),
        Room(202, 2, "Люкс", true),
        Room(203, 3, "Люкс", true),

        Room(301, 1, "Апартаменты", true),
        Room(302, 2, "Апартаменты", true),
        Room(303, 3, "Апартаменты", true)
    };

    int choice = 0;

    while (choice != 5) {
        cout << "\n===== СИСТЕМА ЗАКАЗА ГОСТИНИЦЫ =====\n";
        cout << "1. Создать заявку\n";
        cout << "2. Просмотреть заявки\n";
        cout << "3. Подобрать номер и выставить счет\n";
        cout << "4. Просмотреть список комнат\n";
        cout << "5. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            string name;
            string phone;
            string apartmentClass;
            string arrival;
            string departure;

            int places;
            int days;
            int classChoice;

            cout << "Введите ФИО клиента: ";
            getline(cin, name);

            if (name.empty()) {
                cout << "ФИО не может быть пустым.\n";
                continue;
            }

            cout << "Введите номер телефона: ";
            getline(cin, phone);

            cout << "Введите количество мест: ";
            cin >> places;

            if (!cin || places <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Некорректное количество мест.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nВыберите класс номера:\n";
            cout << "1. Стандарт\n";
            cout << "2. Люкс\n";
            cout << "3. Апартаменты\n";
            cout << "Ваш выбор: ";

            cin >> classChoice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (classChoice == 1)
                apartmentClass = "Стандарт";
            else if (classChoice == 2)
                apartmentClass = "Люкс";
            else if (classChoice == 3)
                apartmentClass = "Апартаменты";
            else {
                cout << "Неверный выбор класса.\n";
                continue;
            }

            cout << "Введите количество дней пребывания: ";
            cin >> days;

            if (!cin || days <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Некорректное количество дней.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Введите дату заезда (ДД-ММ-ГГГГ): ";
            getline(cin, arrival);

            if (!isValidDate(arrival)) {
                cout << "Некорректная дата заезда.\n";
                continue;
            }

            departure = calculateDepartureDate(arrival, days);

            cout << "Дата выезда: " << departure << endl;

            clients.emplace_back(
                static_cast<int>(clients.size()) + 1,
                name,
                phone
            );

            applications.emplace_back(
                static_cast<int>(applications.size()) + 1,
                places,
                apartmentClass,
                to_string(days) + " дней"
            );

            arrivalDates.push_back(arrival);
            departureDates.push_back(departure);

            clients.back().createApplication();
            applications.back().create();
            applications.back().submit();

            cout << "\nЗаявка успешно создана.\n";
        }

        else if (choice == 2) {
            admin.viewApplications();

            if (applications.empty()) {
                cout << "Заявок пока нет.\n";
            }
            else {
                for (size_t i = 0; i < applications.size(); i++) {
                    cout << "\nЗаявка №" << i + 1 << endl;

                    cout << "Клиент: "
                        << clients[i].getFullName() << endl;

                    cout << "Количество мест: "
                        << applications[i].getPlacesCount() << endl;

                    cout << "Класс: "
                        << applications[i].getApartmentClass() << endl;

                    cout << "Время пребывания: "
                        << applications[i].getStayDuration() << endl;

                    cout << "Дата заезда: "
                        << arrivalDates[i] << endl;

                    cout << "Дата выезда: "
                        << departureDates[i] << endl;
                }
            }
        }

        else if (choice == 3) {
            if (applications.empty()) {
                cout << "Сначала необходимо создать заявку.\n";
                continue;
            }

            int applicationNumber;

            cout << "Введите номер заявки: ";
            cin >> applicationNumber;

            if (!cin || applicationNumber < 1 ||
                applicationNumber > static_cast<int>(applications.size())) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Заявка не найдена.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            int index = applicationNumber - 1;
            Application& application = applications[index];

            admin.selectRoom();

            bool roomFound = false;

            for (Room& room : rooms) {
                if (room.getPlacesCount() >= application.getPlacesCount() &&
                    room.getApartmentClass() == application.getApartmentClass() &&
                    room.checkAvailability(
                        arrivalDates[index],
                        departureDates[index]
                    )) {

                    cout << "\nПодходящий номер: "
                        << room.getRoomNumber() << endl;

                    room.reserve(
                        arrivalDates[index],
                        departureDates[index]
                    );

                    roomFound = true;

                    double pricePerDay = 0;

                    if (application.getApartmentClass() == "Стандарт")
                        pricePerDay = 100;
                    else if (application.getApartmentClass() == "Люкс")
                        pricePerDay = 180;
                    else
                        pricePerDay = 250;

                    double total = pricePerDay *
                        stoi(application.getStayDuration());

                    int paymentChoice;
                    string paymentMethod;

                    cout << "\nВыберите способ оплаты:\n";
                    cout << "1. Наличные\n";
                    cout << "2. Банковская карта\n";
                    cout << "3. Безналичный расчет\n";
                    cout << "Ваш выбор: ";

                    cin >> paymentChoice;

                    if (!cin) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Ошибка ввода. Выбраны наличные.\n";
                        paymentMethod = "Наличные";
                    }
                    else {
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        if (paymentChoice == 1)
                            paymentMethod = "Наличные";
                        else if (paymentChoice == 2)
                            paymentMethod = "Банковская карта";
                        else if (paymentChoice == 3)
                            paymentMethod = "Безналичный расчет";
                        else {
                            cout << "Неверный способ оплаты. Выбраны наличные.\n";
                            paymentMethod = "Наличные";
                        }
                    }

                    int paidChoice;

                    cout << "\nПодтвердить оплату?\n";
                    cout << "1. Да\n";
                    cout << "2. Нет\n";
                    cout << "Ваш выбор: ";

                    cin >> paidChoice;

                    bool paid = false;

                    if (cin && paidChoice == 1) {
                        paid = true;
                    }
                    else if (!cin) {
                        cin.clear();
                        cout << "Ошибка ввода. Счет останется неоплаченным.\n";
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    Invoice invoice(
                        applicationNumber,
                        total,
                        "10.12.2026",
                        paid,
                        paymentMethod
                    );

                    invoice.generate();

                    cout << "\nКлиент: "
                        << clients[index].getFullName() << endl;

                    cout << "Номер комнаты: "
                        << room.getRoomNumber() << endl;

                    cout << "Класс номера: "
                        << room.getApartmentClass() << endl;

                    cout << "Дата заезда: "
                        << arrivalDates[index] << endl;

                    cout << "Дата выезда: "
                        << departureDates[index] << endl;

                    cout << "Сумма к оплате: "
                        << total << " BYN\n";

                    break;
                }
            }

            if (!roomFound) {
                cout << "Подходящий свободный номер не найден.\n";
            }
        }

        else if (choice == 4) {
            cout << "\n========== СПИСОК КОМНАТ ==========\n";

            for (const Room& room : rooms) {
                cout << "\nКомната №" << room.getRoomNumber() << endl;

                cout << "Класс: "
                    << room.getApartmentClass() << endl;

                cout << "Количество мест: "
                    << room.getPlacesCount() << endl;

                if (room.checkAvailability()) {
                    cout << "Статус: Свободна\n";
                }
                else {
                    cout << "Статус: Занята\n";

                    cout << "Дата заезда: "
                        << room.getArrivalDate() << endl;

                    cout << "Дата выезда: "
                        << room.getDepartureDate() << endl;
                }
            }

            cout << "\n===================================\n";
        }

        else if (choice != 5) {
            cout << "Такого пункта меню нет.\n";
        }
    }

    cout << "Работа программы завершена.\n";

    return 0;
}