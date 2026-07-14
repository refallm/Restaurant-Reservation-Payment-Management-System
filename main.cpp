#include "RES.h"
#include <iostream>
using namespace std;

int main() {
    ResSystem RS;
    int choice;
    do {
        cout << "\nWelcome to the CheaseCake Factory Restaurant Reservation System (RRS)" << endl;
        cout << "Please choose from the following menu:" << endl;
        cout << "1- Add reservation." << endl;
        cout << "2- choose your dishes." << endl;
        cout << "3- Search for a reservation." << endl;
        cout << "4- Make a payment." << endl;
        cout << "5- Cancel a reservation." << endl;
        cout << "6- Calculate daily income." << endl;
        cout << "7- Update reservation date and time" << endl;
        cout << "8- Display all reservations" << endl;
        cout << "9- Exit." << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1: {
            string name, Phonenum, date, time;
            int nofpeople;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter date (YYYY-MM-DD): ";
            cin >> date;
            cout << "Enter time (HH:NN): ";
            cin >> time;
            cout << "Enter number of people: ";
            cin >> nofpeople;
            cout << "Enter contact number: ";
            cin >> Phonenum;
            RS.addRes(name, date, time, nofpeople, Phonenum);
            cout << "Reservation added successfully and the Booking Fee of 150SAR has been paid." << endl;
            break;
        }
        case 2: {
            string name;
            cout << "enter your name :";
            cin >> name;
            cout << "Enter your dishes from the menu: " << endl;
            cout << "\nchoose 1 for pasta (450 riyal)\nchoose 2 for steak (700 riyal)\nchoose 3 for pizza (200 riyal)" << endl;
            cout << "choose 0 to finish choose from menu" << endl;
            RS.menu(name);
            break;
        }
        case 3: {
            string name;
            cout << "Enter name to search for reservation: ";
            cin >> name;
            RS.searchRes(name);
            break;
        }
        case 4: {
            string name;
            cout << "Enter name to make payment: ";
            cin >> name;
            RS.makePayment(name);
            break;
        }
        case 5: {
            string name;
            cout << "Enter name to cancel reservation: ";
            cin >> name;
            RS.cancelRes(name);
            break;
        }
        case 6: {
            string date;
            cout << "Enter date (YYYY-MM-DD) to calculate daily income: ";
            cin >> date;
            float dailyIncome = RS.calculateDailyIncome(date);
            cout << "Daily income for " << date << ": " << dailyIncome << " SAR" << endl;
            break;
        }
        case 7: {
            string name;
            string newDate, newTime;
            cout << "Enter your name to update Reservition: ";
            cin >> name;
            cout << "Enter new date (YYYY-MM-DD): ";
            cin >> newDate;
            cout << "Enter new time (HH:MM): ";
            cin >> newTime;
            RS.changeDatetime(name, newDate, newTime);
            break;
        }
        case 8: {
            RS.displayRess();
            break;
        }
        case 9:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 9);

    return 0;
}
