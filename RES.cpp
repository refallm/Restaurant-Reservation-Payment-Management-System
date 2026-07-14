#include "RES.h"
#include <iostream>
using namespace std;

ResSystem::ResSystem() {
    rptr = NULL;
    c = 0;
}
// this fucntion for display Reservation information 
void ResSystem::printReceipt(Reservation* reservation) {
    cout << "Name: " << reservation->name << endl;
    cout << "Date: " << reservation->date << endl;
    cout << "Time: " << reservation->time << endl;
    cout << "Number of People: " << reservation->nofpeople << endl;
    cout << "Contact Number: " << reservation->Phonenum << endl;
    cout << "Bill Amount: " << reservation->total_bill << " SAR" << endl;
    cout << "Status: " << reservation->status << endl;
    cout << "------------------------" << endl;
}
// this function for add new reservation and errange the reservation by date&time (done by :Jood)
void ResSystem::addRes(string name, string date, string time, int nofpeople, string Phonenum) {
    Reservation* newReservation = new Reservation;
    newReservation->name = name;
    c++;
    newReservation->date = date;
    newReservation->time = time;
    newReservation->nofpeople = nofpeople;
    newReservation->Phonenum = Phonenum;
    newReservation->status = "Confirmed";
    newReservation->next = NULL;
    if (rptr == NULL || date + " " + time < rptr->date + " " + rptr->time) {
        newReservation->next = rptr;
        rptr = newReservation;
    }
    else {
        Reservation* current = rptr;
        while (current->next != NULL && date + " " + time > current->next->date + " " + current->next->time) {
            current = current->next;
        }
        newReservation->next = current->next;
        current->next = newReservation;
    }
}
// this function for show all Reservation orderd by date&time (done by: Aryam)
void ResSystem::displayRess() {
    Reservation* current = rptr;
    if (current == NULL) {
        cout << "No reservations found." << endl;
        return;
    }
    cout << "All Reservations:" << endl;
    while (current != NULL) {
        printReceipt(current);
        current = current->next;
    }
}
// this function for calculate Daily Income amoumt for a day (done by:Rafa)
float ResSystem::calculateDailyIncome(string date) {
    float income = 0.0;
    Reservation* current = rptr;
    while (current != NULL) {
        if (current->date == date && (current->status == "Completed" || current->status == "Confirmed")) {
            income += current->totalPrice - FEE;
        }
        current = current->next;
    }
    return income;
}
// this function for paying the bill amount wihtout FEE (done by:Taif)
void ResSystem::makePayment(string name) {
    Reservation* current = rptr;
    while (current != NULL) {
        if (current->name == name && current->status == "Confirmed") {
            current->total_bill = current->totalPrice - FEE;
            current->status = "Completed";
            cout << "Payment of " << current->totalPrice - FEE << " SAR made successfully for reservation by " << name << "." << endl;
            return;
        }
        current = current->next;
    }
    cerr << "No confirmed reservation found with the given name." << endl;
}
// this function for looking for Reservation with specific name and display it if it found (done by: Refal)
void ResSystem::searchRes(string name) {
    Reservation* current = rptr;
    bool found = false;
    while (current != NULL) {
        if (current->name == name) {
            cout << "Reservation found:" << endl;
            printReceipt(current);
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        cerr << "No reservation found with the given name." << endl;
    }
}
// this function for cancel Reservation and could replace it with new Reservation with same date&time (done by:Furat)
void ResSystem::cancelRes(string name) {
    Reservation* current = rptr;
    Reservation* prev = NULL;
    while (current != NULL) {
        if (current->name == name) {
            if (current == NULL) {
                cout << "Reservation by " << name << " not found." << endl;
                return;
            }
            else if (current->status == "Completed") {
                cout << "Cannot cancel a reservation that is completed." << endl;
                return;
            }
            current->status = "Cancelled";
            cout << "Reservation by " << name << " has been cancelled." << endl;
            char rep;
            cout << "\nDo you want to replace this cancellation? (y/n): ";
            cin >> rep;
            switch (rep) {
            case 'y':
            case 'Y': {
                string name, Phonenum;
                int nofpeople;
                float billAmount;
                cout << "Enter name: ";
                cin >> name;
                cout << "Enter number of people: ";
                cin >> nofpeople;
                cout << "Enter contact number: ";
                cin >> Phonenum;
                addRes(name, current->date, current->time, nofpeople, Phonenum);
                break;
            }
            case 'n':
            case 'N': {
                return;
                break;
            }
            }
        }
        current = current->next;
    }
}
// this function to update date&time if customer wants to change it 
void ResSystem::changeDatetime(string name, string newDate, string newTime) {
    Reservation* current = rptr;
    while (current != NULL && current->name != name) {
        current = current->next;
    }
    if (current == NULL) {
        cout << "Reservation with this name " << name << " not found." << endl;
    }
    else {
        current->date = newDate;
        current->time = newTime;
        cout << "Reservation date and time updated successfully." << endl;
    }
}
// this menu for order dishes and compute the total price (done by:Bayan)
void ResSystem::menu(string name) {
    Reservation* current = rptr;
    int choiceNumber;
    while (current != NULL) {
        if (current->name == name) {
            do {
                cin >> choiceNumber;
                if (choiceNumber == 0) {
                    cout << "calculating total price...." << endl;
                    break;
                }
                if (choiceNumber == 1)
                    current->totalPrice += 450;
                else if (choiceNumber == 2)
                    current->totalPrice += 700;
                else if (choiceNumber == 3)
                    current->totalPrice += 200;
            } while (true);
            cout << "your total price is:" << current->totalPrice;
        }
        current = current->next;
    }
}
