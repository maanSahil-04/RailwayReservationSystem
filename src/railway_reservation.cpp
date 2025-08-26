#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ======== Train & Reservation Structures ========
struct Train {
    int trainNo;
    string trainName;
    string source;
    string destination;
    int seats;
};

struct Reservation {
    int reservationId;
    string passengerName;
    int trainNo;
};

// ======== Global Data ========
vector<Train> trains;
vector<Reservation> reservations;
int reservationCounter = 1;

// ======== Passenger Functions ========
void viewTrains() {
    cout << "\n=== 🚆 Available Trains ===\n";
    if (trains.empty()) {
        cout << "No trains available.\n";
        return;
    }
    for (auto &t : trains) {
        cout << "Train No: " << t.trainNo
             << ", Name: " << t.trainName
             << ", From: " << t.source
             << " -> To: " << t.destination
             << ", Seats: " << t.seats << "\n";
    }
}

void bookTicket() {
    string name;
    int trainNo;
    cout << "Enter your name: ";
    cin >> name;
    cout << "Enter Train No: ";
    cin >> trainNo;

    for (auto &t : trains) {
        if (t.trainNo == trainNo && t.seats > 0) {
            Reservation r{reservationCounter++, name, trainNo};
            reservations.push_back(r);
            t.seats--;
            cout << "✅ Ticket booked! Reservation ID: " << r.reservationId << "\n";
            return;
        }
    }
    cout << "❌ Booking failed. Train not found or full.\n";
}

void cancelTicket() {
    int resId;
    cout << "Enter Reservation ID to cancel: ";
    cin >> resId;

    for (auto it = reservations.begin(); it != reservations.end(); ++it) {
        if (it->reservationId == resId) {
            for (auto &t : trains) {
                if (t.trainNo == it->trainNo) t.seats++;
            }
            reservations.erase(it);
            cout << "✅ Ticket cancelled.\n";
            return;
        }
    }
    cout << "❌ Reservation not found.\n";
}

void viewReservations() {
    cout << "\n=== 🎟️ Reservations ===\n";
    if (reservations.empty()) {
        cout << "No reservations.\n";
        return;
    }
    for (auto &r : reservations) {
        cout << "Reservation ID: " << r.reservationId
             << ", Passenger: " << r.passengerName
             << ", Train No: " << r.trainNo << "\n";
    }
}

void passengerMenu() {
    int choice;
    do {
        cout << "\n=== 👤 Passenger Menu ===\n";
        cout << "1. View Trains\n";
        cout << "2. Book Ticket\n";
        cout << "3. Cancel Ticket\n";
        cout << "4. View Reservations\n";
        cout << "5. Back\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: viewTrains(); break;
            case 2: bookTicket(); break;
            case 3: cancelTicket(); break;
            case 4: viewReservations(); break;
            case 5: cout << "Returning...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
}

// ======== Admin Functions ========
void addTrain() {
    Train t;
    cout << "Enter Train No: "; cin >> t.trainNo;
    cout << "Enter Train Name: "; cin >> t.trainName;
    cout << "Enter Source: "; cin >> t.source;
    cout << "Enter Destination: "; cin >> t.destination;
    cout << "Enter Seats: "; cin >> t.seats;
    trains.push_back(t);
    cout << "✅ Train added.\n";
}

void removeTrain() {
    int trainNo;
    cout << "Enter Train No to remove: ";
    cin >> trainNo;

    for (auto it = trains.begin(); it != trains.end(); ++it) {
        if (it->trainNo == trainNo) {
            trains.erase(it);
            cout << "✅ Train removed.\n";
            return;
        }
    }
    cout << "❌ Train not found.\n";
}

void adminMenu() {
    int choice;
    do {
        cout << "\n=== 👨‍💼 Admin Menu ===\n";
        cout << "1. Add Train\n";
        cout << "2. View Trains\n";
        cout << "3. Remove Train\n";
        cout << "4. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addTrain(); break;
            case 2: viewTrains(); break;
            case 3: removeTrain(); break;
            case 4: cout << "Logging out...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 4);
}

bool adminLogin() {
    string user, pass;
    cout << "Enter Admin Username: ";
    cin >> user;
    cout << "Enter Admin Password: ";
    cin >> pass;
    return (user == "admin" && pass == "1234");
}

// ======== Main Menu ========
int main() {
    int choice;
    do {
        cout << "\n=== Railway Reservation System ===\n";
        cout << "1. Admin Login\n";
        cout << "2. Passenger Menu\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                if (adminLogin()) adminMenu();
                else cout << "❌ Invalid credentials!\n";
                break;
            case 2: passengerMenu(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 3);

    return 0;
}