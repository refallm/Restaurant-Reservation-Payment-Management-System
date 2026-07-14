#ifndef RESERVATION_SYSTEM_H
#define RESERVATION_SYSTEM_H

#include <iostream>
#include <string>
using namespace std;

#define FEE 150

struct Reservation {
    string name;
    string Phonenum;
    int nofpeople;
    string date;
    string time;
    string status;
    float total_bill;
    int totalPrice;
    Reservation* next;
};

class ResSystem {
private:
    Reservation* rptr;
    int c;
    void printReceipt(Reservation* reservation);

public:
    ResSystem();
    void addRes(string name, string date, string time, int nofpeople, string Phonenum);
    void searchRes(string name);
    void makePayment(string name);
    void cancelRes(string name);
    void displayRess();
    void changeDatetime(string name, string newDate, string newTime);
    float calculateDailyIncome(string date);
    void menu(string name);
};

#endif
