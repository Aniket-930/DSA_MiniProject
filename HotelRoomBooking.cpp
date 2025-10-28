#include <iostream>
#include <string>
#include <queue>
#include <list>
#include <map>
#include <vector>
using namespace std;

struct Booking {
    int roomNo;
    string customerName;
    bool checkedIn; 
};

class Hotel {
    int totalRooms;
    bool *rooms; 
    list<Booking> bookings; 
    queue<string> waitingList; 

public:
    Hotel(int n) {
        totalRooms = n;
        rooms = new bool[n];
        for (int i = 0; i < n; i++)
            rooms[i] = false;
    }

    void bookRoom(string name) {
        for (int i = 0; i < totalRooms; i++) {
            if (!rooms[i]) {
                rooms[i] = true;
                Booking b = {i + 1, name, false};
                bookings.push_back(b);
                cout << "✅ Room " << i + 1 << " booked for " << name << ".\n";
                return;
            }
        }
        cout << "⚠ All rooms are full! Added " << name << " to waiting list.\n";
        waitingList.push(name);
    }

    void cancelBooking(string name) {
    for (auto it = bookings.begin(); it != bookings.end(); ++it) {
        if (it->customerName == name) {
            if (it->checkedIn) {
                cout << "⚠ Cannot cancel booking. " << name 
                     << " has already checked in.\n";
                return;
            }

            int freedRoom = it->roomNo;
            rooms[freedRoom - 1] = false;
            bookings.erase(it);
            cout << "🗑 Booking cancelled for " << name 
                 << ". Room " << freedRoom << " is now free.\n";

            if (!waitingList.empty()) {
                string next = waitingList.front();
                waitingList.pop();
                bookRoom(next);
            }
            return;
        }
    }
    cout << "❌ No booking found under name " << name << ".\n";
}


    void checkIn(string name) {
        for (auto &b : bookings) {
            if (b.customerName == name) {
                if (b.checkedIn) {
                    cout << "⚠ " << name << " is already checked in.\n";
                    return;
                }
                b.checkedIn = true;
                cout << "🏠 " << name << " has checked in successfully.\n";
                return;
            }
        }
        cout << "❌ No booking found under name " << name << ".\n";
    }

    void checkOut(string name) {
        for (auto it = bookings.begin(); it != bookings.end(); ++it) {
            if (it->customerName == name) {
                if (!it->checkedIn) {
                    cout << "⚠ " << name << " cannot check out without checking in first.\n";
                    return;
                }
                int freedRoom = it->roomNo;
                rooms[freedRoom - 1] = false;
                bookings.erase(it);
                cout << "🚪 " << name << " checked out successfully. Room " << freedRoom << " is now free.\n";

                if (!waitingList.empty()) {
                    string next = waitingList.front();
                    waitingList.pop();
                    bookRoom(next);
                }
                return;
            }
        }
        cout << "❌ No active booking found for " << name << ".\n";
    }

    void viewBookings() {
        if (bookings.empty()) {
            cout << "No active bookings.\n";
            return;
        }
        cout << "\nCurrent Bookings:\n";
        for (auto &b : bookings) {
            cout << "Room " << b.roomNo << " - " << b.customerName
                 << (b.checkedIn ? " (Checked In)" : " (Not Checked In)") << endl;
        }
    }

    void viewWaitingList() {
        if (waitingList.empty()) {
            cout << "No one in waiting list.\n";
            return;
        }
        cout << "\nWaiting List:\n";
        queue<string> temp = waitingList;
        while (!temp.empty()) {
            cout << temp.front() << endl;
            temp.pop();
        }
    }
};

class NearbyHotels {
    map<string, vector<string>> adjList;

public:
    void addConnection(string h1, string h2) {
        adjList[h1].push_back(h2);
        adjList[h2].push_back(h1);
    }

    void showConnections() {
        cout << "\nNearby Hotels Map:\n";
        for (auto &pair : adjList) {
            cout << pair.first << " -> ";
            for (auto &neighbor : pair.second)
                cout << neighbor << " ";
            cout << endl;
        }
    }
};
int main() {
    Hotel h(3); 
    NearbyHotels graph;

    graph.addConnection("Hotel Taj", "Hotel Royal");
    graph.addConnection("Hotel Royal", "Hotel hill top");
    graph.addConnection("Hotel hill top","Hotel Taj");

    int choice;
    string name;

    do {
        cout << "\n===== HOTEL BOOKING SYSTEM =====";
        cout << "\n1. Book Room";
        cout << "\n2. Cancel Booking";
        cout << "\n3. Check-In";
        cout << "\n4. Check-Out";
        cout << "\n5. View All Bookings";
        cout << "\n6. View Waiting List";
        cout << "\n7. Show Nearby Hotels (Graph)";
        cout << "\n0. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter customer name: ";
            cin >> name;
            h.bookRoom(name);
            break;
        case 2:
            cout << "Enter customer name to cancel: ";
            cin >> name;
            h.cancelBooking(name);
            break;
        case 3:
            cout << "Enter customer name to check in: ";
            cin >> name;
            h.checkIn(name);
            break;
        case 4:
            cout << "Enter customer name to check out: ";
            cin >> name;
            h.checkOut(name);
            break;
        case 5:
            h.viewBookings();
            break;
        case 6:
            h.viewWaitingList();
            break;
        case 7:
            graph.showConnections();
            break;
        case 0:
            cout << "Thank you for using Hotel Booking System!\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
