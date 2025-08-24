#include <bits/stdc++.h>
using namespace std;

// ------------------------- Passenger Class -------------------------
class Passenger {
private:
    string name;
    int age;
    string gender;

public:
    Passenger(string n = "", int a = 0, string g = "")
        : name(n), age(a), gender(g) {}

    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
};

// ------------------------- Train Class -------------------------
class Train {
private:
    int trainNumber;
    string trainName;
    string source, destination;
    int totalSeats;
    int availableSeats;

public:
    Train(int num = 0, string name = "", string src = "", string dest = "", int seats = 0)
        : trainNumber(num), trainName(name), source(src),
          destination(dest), totalSeats(seats), availableSeats(seats) {}

    int getTrainNumber() const { return trainNumber; }
    string getTrainName() const { return trainName; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    int getTotalSeats() const { return totalSeats; }
    int getAvailableSeats() const { return availableSeats; }

    bool bookSeat() {
        if (availableSeats > 0) {
            availableSeats--;
            return true;
        }
        return false;
    }

    void cancelSeat() {
        if (availableSeats < totalSeats)
            availableSeats++;
    }

    void display() const {
        cout << "Train No: " << trainNumber
             << ", Name: " << trainName
             << ", From: " << source
             << ", To: " << destination
             << ", Available Seats: " << availableSeats << endl;
    }
};

// ------------------------- Reservation Class -------------------------
class Reservation {
private:
    Train* train;      // FIXED: pointer instead of reference
    Passenger passenger;
    int seatNumber;

public:
    Reservation(Train* t = nullptr, Passenger p = Passenger(), int seat = 0)
        : train(t), passenger(p), seatNumber(seat) {}

    void display() const {
        cout << "Passenger: " << passenger.getName()
             << ", Train: " << train->getTrainName()
             << ", Seat: " << seatNumber << endl;
    }

    Train* getTrain() const { return train; }
    Passenger getPassenger() const { return passenger; }
    int getSeatNumber() const { return seatNumber; }
};

// ------------------------- Reservation System -------------------------
class ReservationSystem {
private:
    vector<Train> trains;
    vector<Reservation> reservations;

public:
    void addTrain(int num, string name, string src, string dest, int seats) {
        trains.push_back(Train(num, name, src, dest, seats));
    }

    void viewTrains() {
        for (auto& train : trains) {
            train.display();
        }
    }

    Train* findTrain(int trainNumber) {
        for (auto& train : trains) {
            if (train.getTrainNumber() == trainNumber)
                return &train;
        }
        return nullptr;
    }

    void bookTicket(string name, int age, string gender, int trainNumber) {
        Train* train = findTrain(trainNumber);
        if (train == nullptr) {
            cout << "❌ Train not found!" << endl;
            return;
        }

        if (train->bookSeat()) {
            int seatNum = train->getTotalSeats() - train->getAvailableSeats();
            Passenger p(name, age, gender);
            reservations.push_back(Reservation(train, p, seatNum));
            cout << "✅ Ticket booked successfully!" << endl;
        } else {
            cout << "❌ No seats available!" << endl;
        }
    }

    void cancelTicket(string name, int trainNumber) {
        for (auto it = reservations.begin(); it != reservations.end(); ++it) {
            if (it->getPassenger().getName() == name &&
                it->getTrain()->getTrainNumber() == trainNumber) {
                it->getTrain()->cancelSeat();
                reservations.erase(it);
                cout << "✅ Ticket cancelled successfully!" << endl;
                return;
            }
        }
        cout << "❌ Reservation not found!" << endl;
    }

    void viewReservations() {
        if (reservations.empty()) {
            cout << "No reservations yet." << endl;
            return;
        }
        for (auto& r : reservations) {
            r.display();
        }
    }
};

// ------------------------- Main Menu -------------------------
int main() {
    ReservationSystem system;

    // Pre-added trains (Admin work)
    system.addTrain(101, "Rajdhani Express", "Delhi", "Mumbai", 5);
    system.addTrain(102, "Shatabdi Express", "Delhi", "Chennai", 3);
    system.addTrain(103, "Duronto Express", "Delhi", "Kolkata", 4);

    int choice;
    do {
        cout << "\n=== 🚆 Railway Reservation System ===" << endl;
        cout << "1. View Trains" << endl;
        cout << "2. Book Ticket" << endl;
        cout << "3. Cancel Ticket" << endl;
        cout << "4. View Reservations" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            system.viewTrains();
        } else if (choice == 2) {
            string name, gender;
            int age, trainNumber;
            cout << "Enter Passenger Name: ";
            cin >> name;
            cout << "Enter Age: ";
            cin >> age;
            cout << "Enter Gender: ";
            cin >> gender;
            cout << "Enter Train Number: ";
            cin >> trainNumber;
            system.bookTicket(name, age, gender, trainNumber);
        } else if (choice == 3) {
            string name;
            int trainNumber;
            cout << "Enter Passenger Name: ";
            cin >> name;
            cout << "Enter Train Number: ";
            cin >> trainNumber;
            system.cancelTicket(name, trainNumber);
        } else if (choice == 4) {
            system.viewReservations();
        } else if (choice == 5) {
            cout << "Exiting..." << endl;
        } else {
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);

    return 0;
}