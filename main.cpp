#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

namespace UI {
    const string RESET = "\033[0m";
    const string NAVY = "\033[38;5;33m";
    const string CYAN = "\033[38;5;51m";
    const string PURPLE = "\033[38;5;141m";
    const string GREEN = "\033[38;5;82m";
    const string YELLOW = "\033[38;5;220m";
    const string RED = "\033[38;5;203m";
    const string WHITE = "\033[97m";
    const string DIM = "\033[38;5;245m";

    void line(char c='=', int width=76, const string& color=CYAN) {
        cout << color;
        for (int i=0; i<width; ++i) cout << c;
        cout << RESET << '\n';
    }
    void title(const string& heading) {
        cout << "\n";
        line();
        cout << NAVY << "                         NOVA BUS LINES\n" << RESET;
        cout << PURPLE << "                    SMART BUS RESERVATION PORTAL\n" << RESET;
        line();
        cout << YELLOW << "                         " << heading << RESET << "\n";
        line('-', 76, DIM);
    }
    void success(const string& s) { cout << GREEN << "[SUCCESS] " << s << RESET << '\n'; }
    void error(const string& s) { cout << RED << "[ERROR]   " << s << RESET << '\n'; }
    void info(const string& s) { cout << CYAN << "[INFO]    " << s << RESET << '\n'; }
    void pause() {
        cout << "\n" << DIM << "Press ENTER to return to Home Page..." << RESET;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }
}

struct Booking {
    int id{};
    string passenger;
    int seat{};
    double fare{};
};

class Bus {
private:
    string busName = "NOVA Executive";
    string busNumber = "NBL-204";
    string departure = "Islamabad";
    string destination = "Lahore";
    string travelClass = "Executive AC";
    int totalSeats = 40;
    double fare = 2500.0;
public:
    string getName() const { return busName; }
    string getNumber() const { return busNumber; }
    string getDeparture() const { return departure; }
    string getDestination() const { return destination; }
    string getClass() const { return travelClass; }
    int getTotalSeats() const { return totalSeats; }
    double getFare() const { return fare; }
};

class ReservationSystem {
private:
    Bus bus;
    vector<Booking> bookings;
    const string fileName = "bookings.txt";
    int nextId = 1001;

    int readInt(const string& prompt, int low, int high) {
        int value;
        while (true) {
            cout << UI::CYAN << prompt << UI::RESET;
            if (cin >> value && value >= low && value <= high) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            UI::error("Enter a valid number between " + to_string(low) + " and " + to_string(high) + ".");
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string readName() {
        string name;
        while (true) {
            cout << UI::CYAN << "Passenger name: " << UI::RESET;
            getline(cin, name);
            if (!name.empty() && name.find('|') == string::npos) return name;
            UI::error("Name cannot be empty or contain the | character.");
        }
    }

    bool seatBooked(int seat) const {
        return any_of(bookings.begin(), bookings.end(),
                      [seat](const Booking& b){ return b.seat == seat; });
    }

    const Booking* findById(int id) const {
        auto it = find_if(bookings.begin(), bookings.end(),
                          [id](const Booking& b){ return b.id == id; });
        return it == bookings.end() ? nullptr : &(*it);
    }

    void saveBookings() const {
        ofstream out(fileName);
        if (!out) {
            UI::error("Could not write bookings.txt. Check folder permissions.");
            return;
        }
        for (const auto& b : bookings)
            out << b.id << '|' << b.passenger << '|' << b.seat << '|' << fixed
                << setprecision(2) << b.fare << '\n';
    }

    void loadBookings() {
        ifstream in(fileName);
        if (!in) return; // First run: file will be created on first save.
        string row;
        int maxId = 1000;
        while (getline(in, row)) {
            stringstream ss(row);
            string idText, name, seatText, fareText;
            if (!getline(ss, idText, '|') || !getline(ss, name, '|') ||
                !getline(ss, seatText, '|') || !getline(ss, fareText, '|')) continue;
            try {
                Booking b{stoi(idText), name, stoi(seatText), stod(fareText)};
                if (b.id > 0 && b.seat >= 1 && b.seat <= bus.getTotalSeats() &&
                    b.fare >= 0 && !seatBooked(b.seat)) {
                    bookings.push_back(b);
                    maxId = max(maxId, b.id);
                }
            } catch (...) { /* Ignore malformed records safely. */ }
        }
        nextId = maxId + 1;
    }

    void pageFooter() const {
        UI::line('-', 76, UI::DIM);
        cout << UI::DIM << "  0. Return to Home Page" << UI::RESET << '\n';
    }

    void showTicket(const Booking& b) const {
        UI::line('*', 62, UI::GREEN);
        cout << UI::GREEN << "                 TICKET CONFIRMED" << UI::RESET << '\n';
        UI::line('*', 62, UI::GREEN);
        cout << left << setw(23) << " Booking ID" << ": " << UI::YELLOW << b.id << UI::RESET << '\n'
             << left << setw(23) << " Passenger" << ": " << b.passenger << '\n'
             << left << setw(23) << " Bus" << ": " << bus.getName() << " (" << bus.getNumber() << ")\n"
             << left << setw(23) << " Route" << ": " << bus.getDeparture() << " -> " << bus.getDestination() << '\n'
             << left << setw(23) << " Seat" << ": " << UI::GREEN << b.seat << UI::RESET << '\n'
             << left << setw(23) << " Travel Class" << ": " << bus.getClass() << '\n'
             << left << setw(23) << " Fare" << ": PKR " << fixed << setprecision(2) << b.fare << '\n';
        UI::line('*', 62, UI::GREEN);
    }

public:
    ReservationSystem() { loadBookings(); }

    void home() const {
        UI::title("WELCOME ABOARD");
        cout << UI::WHITE << "              Your journey, made simple and comfortable.\n\n" << UI::RESET;
        cout << UI::CYAN << "                 [ 1 ]  Bus Details\n"
             << "                 [ 2 ]  Seat Map\n"
             << "                 [ 3 ]  Book a Ticket\n"
             << "                 [ 4 ]  All Bookings\n"
             << "                 [ 5 ]  Find Reservation\n"
             << "                 [ 6 ]  Cancel Reservation\n"
             << "                 [ 7 ]  Travel Summary\n"
             << "                 [ 8 ]  Exit\n" << UI::RESET;
        UI::line();
        cout << UI::DIM << "                    NOVA | Travel with confidence\n" << UI::RESET;
    }

    void busDetails() const {
        UI::title("BUS DETAILS");
        cout << left << setw(25) << "Bus Name" << ": " << bus.getName() << '\n'
             << left << setw(25) << "Bus Number" << ": " << bus.getNumber() << '\n'
             << left << setw(25) << "Departure City" << ": " << bus.getDeparture() << '\n'
             << left << setw(25) << "Destination City" << ": " << bus.getDestination() << '\n'
             << left << setw(25) << "Total Seats" << ": " << bus.getTotalSeats() << '\n'
             << left << setw(25) << "Ticket Fare" << ": PKR " << fixed << setprecision(2) << bus.getFare() << '\n'
             << left << setw(25) << "Travel Class" << ": " << bus.getClass() << '\n';
        pageFooter();
    }

    void seatMap() const {
        UI::title("SEAT MAP");
        cout << UI::GREEN << "  GREEN = Available   " << UI::RED << "RED = Booked" << UI::RESET << "\n\n";
        cout << "                         DRIVER\n\n";
        for (int seat=1; seat<=bus.getTotalSeats(); ++seat) {
            bool booked = seatBooked(seat);
            cout << (booked ? UI::RED : UI::GREEN)
                 << "[" << setw(2) << setfill('0') << seat << "]" << UI::RESET
                 << setfill(' ');
            if (seat % 4 == 0) cout << '\n';
            else if (seat % 4 == 2) cout << "       AISLE       ";
            else cout << "  ";
        }
        cout << "\n";
        pageFooter();
    }

    void bookTicket() {
        UI::title("BOOK A TICKET");
        if (bookings.size() >= static_cast<size_t>(bus.getTotalSeats())) {
            UI::error("All seats are currently booked.");
            pageFooter(); return;
        }
        cout << "Route: " << bus.getDeparture() << " -> " << bus.getDestination()
             << " | Fare: PKR " << fixed << setprecision(2) << bus.getFare() << "\n\n";
        cout << UI::GREEN << "Available seats: " << UI::RESET;
        for (int s=1; s<=bus.getTotalSeats(); ++s)
            if (!seatBooked(s)) cout << s << ' ';
        cout << "\n\n";
        string name = readName();
        int seat = readInt("Select seat number (1-40): ", 1, bus.getTotalSeats());
        if (seatBooked(seat)) {
            UI::error("That seat has already been booked. Please try again.");
            pageFooter(); return;
        }
        Booking b{nextId++, name, seat, bus.getFare()};
        bookings.push_back(b);
        saveBookings();
        showTicket(b);
        pageFooter();
    }

    void allBookings() const {
        UI::title("ALL BOOKINGS");
        if (bookings.empty()) {
            UI::info("There are no active bookings yet.");
        } else {
            cout << left << setw(10) << "ID" << setw(22) << "Passenger"
                 << setw(13) << "Bus No." << setw(8) << "Seat"
                 << setw(15) << "Departure" << setw(13) << "Destination" << "Fare\n";
            UI::line('-', 95, UI::DIM);
            for (const auto& b : bookings) {
                cout << left << setw(10) << b.id << setw(22) << b.passenger.substr(0,20)
                     << setw(13) << bus.getNumber() << setw(8) << b.seat
                     << setw(15) << bus.getDeparture() << setw(13) << bus.getDestination()
                     << "PKR " << fixed << setprecision(0) << b.fare << '\n';
            }
        }
        pageFooter();
    }

    void findReservation() {
        UI::title("FIND RESERVATION");
        int id = readInt("Enter Booking ID (1001 or above): ", 1, numeric_limits<int>::max());
        const Booking* b = findById(id);
        if (b) showTicket(*b);
        else UI::error("No active reservation found with Booking ID " + to_string(id) + ".");
        pageFooter();
    }

    void cancelReservation() {
        UI::title("CANCEL RESERVATION");
        int id = readInt("Enter Booking ID to cancel: ", 1, numeric_limits<int>::max());
        auto it = find_if(bookings.begin(), bookings.end(),
                          [id](const Booking& b){ return b.id == id; });
        if (it == bookings.end()) {
            UI::error("No active reservation found with that Booking ID.");
        } else {
            cout << "Passenger: " << it->passenger << " | Seat: " << it->seat << '\n';
            cout << UI::YELLOW << "Confirm cancellation? (y/n): " << UI::RESET;
            char choice; cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice == 'y' || choice == 'Y') {
                bookings.erase(it);
                saveBookings();
                UI::success("Reservation cancelled. The seat is now available.");
            } else UI::info("Cancellation aborted.");
        }
        pageFooter();
    }

    void travelSummary() const {
        UI::title("TRAVEL SUMMARY");
        int booked = static_cast<int>(bookings.size());
        int available = bus.getTotalSeats() - booked;
        double occupancy = 100.0 * booked / bus.getTotalSeats();
        double revenue = 0;
        for (const auto& b : bookings) revenue += b.fare;
        cout << UI::PURPLE << "                    LIVE TRAVEL DASHBOARD\n\n" << UI::RESET;
        cout << UI::CYAN << "  Total Seats       " << UI::WHITE << setw(8) << bus.getTotalSeats() << UI::RESET << '\n';
        cout << UI::RED << "  Booked Seats      " << UI::WHITE << setw(8) << booked << UI::RESET << '\n';
        cout << UI::GREEN << "  Available Seats   " << UI::WHITE << setw(8) << available << UI::RESET << '\n';
        cout << UI::YELLOW << "  Occupancy         " << UI::WHITE << setw(7) << fixed << setprecision(1) << occupancy << "%" << UI::RESET << '\n';
        cout << UI::PURPLE << "  Ticket Revenue    " << UI::WHITE << " PKR " << fixed << setprecision(2) << revenue << UI::RESET << '\n';
        UI::line('-', 76, UI::DIM);
        cout << "  " << UI::GREEN;
        int bars = static_cast<int>(occupancy / 5);
        for (int i=0; i<bars; ++i) cout << '#';
        cout << UI::DIM;
        for (int i=bars; i<20; ++i) cout << '-';
        cout << UI::RESET << "  " << fixed << setprecision(1) << occupancy << "% occupied\n";
        pageFooter();
    }

    void run() {
        while (true) {
            home();
            int choice = readInt("Select an option (1-8): ", 1, 8);
            if (choice == 8) {
                UI::title("THANK YOU");
                UI::success("Thank you for choosing NOVA BUS LINES. Have a safe journey!");
                break;
            }
            switch (choice) {
                case 1: busDetails(); break;
                case 2: seatMap(); break;
                case 3: bookTicket(); break;
                case 4: allBookings(); break;
                case 5: findReservation(); break;
                case 6: cancelReservation(); break;
                case 7: travelSummary(); break;
            }
            UI::pause();
        }
    }
};

int main() {
    // Enable ANSI escape sequences in modern Windows terminals and VS Code terminal.
    #ifdef _WIN32
    system("");
    #endif
    ReservationSystem app;
    app.run();
    return 0;
}
