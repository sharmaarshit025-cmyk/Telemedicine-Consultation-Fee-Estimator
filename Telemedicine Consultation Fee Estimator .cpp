
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>
#include <limits>
#include <cctype>
using namespace std;

// Base class
class Consultation {
protected:
    string patientName;
    int duration;
    bool repeatPatient;
    const double platformCharge;

    void validateFee(double fee) {
        if (fee < 0)
            throw invalid_argument("Negative fee is not allowed.");
    }

public:
    Consultation(string name, int time, bool repeat, double charge)
        : patientName(name), duration(time),
          repeatPatient(repeat), platformCharge(charge) {

        if (time <= 0)
            throw invalid_argument("Invalid consultation duration.");

        validateFee(charge);
    }

    virtual double fee() const = 0;

    virtual string getType() const = 0;

    string getName() const {
        return patientName;
    }

    virtual ~Consultation() {}
};

// General consultation
class GeneralConsult : public Consultation {
public:
    GeneralConsult(string name, int time, bool repeat)
        : Consultation(name, time, repeat, 50) {}

    double fee() const override {
        double base = 300;
        double durationCharge = duration * 2;
        double total = base + durationCharge + platformCharge;

        if (repeatPatient)
            total = total * 0.90;

        return total;
    }

    string getType() const override {
        return "General";
    }
};

// Specialist consultation
class SpecialistConsult : public Consultation {
public:
    SpecialistConsult(string name, int time, bool repeat)
        : Consultation(name, time, repeat, 50) {}

    double fee() const override {
        double base = 700;
        double durationCharge = duration * 5;
        double total = base + durationCharge + platformCharge;

        if (repeatPatient)
            total = total * 0.90;

        return total;
    }

    string getType() const override {
        return "Specialist";
    }
};

// Follow-up consultation
class FollowUpConsult : public Consultation {
public:
    FollowUpConsult(string name, int time, bool repeat)
        : Consultation(name, time, repeat, 50) {}

    double fee() const override {
        double base = 200;
        double durationCharge = duration * 2;
        double total = base + durationCharge + platformCharge;

        if (repeatPatient)
            total = total * 0.80;

        return total;
    }

    string getType() const override {
        return "Follow-up";
    }
};

// Booking desk
class BookingDesk {
public:
    void printStatement(const vector<unique_ptr<Consultation>>& bookings) {
        double totalAmount = 0;

        cout << fixed << setprecision(2);
        cout << "\n------ CONSULTATION FEE STATEMENT ------\n";

        for (const auto& booking : bookings) {
            double amount = booking->fee();

            cout << "\nPatient: " << booking->getName();
            cout << "\nType: " << booking->getType();
            cout << "\nFee: Rs. " << amount << "\n";

            totalAmount += amount;
        }

        cout << "\n----------------------------------------";
        cout << "\nTotal Bookings: " << bookings.size();
        cout << "\nTotal Amount: Rs. " << totalAmount;
        cout << "\n----------------------------------------\n";
    }
};

int readInteger(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        if (cin.eof())
            throw runtime_error("Input ended unexpectedly.");

        cout << "Please enter a valid whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    try {
        int bookingCount;
        do {
            bookingCount = readInteger("How many consultations would you like to book? ");
            if (bookingCount <= 0)
                cout << "Please enter at least one booking.\n";
        } while (bookingCount <= 0);

        vector<unique_ptr<Consultation>> bookings;
        bookings.reserve(bookingCount);

        for (int i = 0; i < bookingCount; ++i) {
            cout << "\nBooking " << i + 1 << " of " << bookingCount << "\n";

            string patientName;
            do {
                cout << "Patient name: ";
                getline(cin, patientName);
                if (patientName.empty())
                    cout << "Patient name cannot be empty.\n";
            } while (patientName.empty());

            int consultationType;
            do {
                cout << "Consultation type (1. General, 2. Specialist, 3. Follow-up): ";
                consultationType = readInteger("");
                if (consultationType < 1 || consultationType > 3)
                    cout << "Please choose 1, 2, or 3.\n";
            } while (consultationType < 1 || consultationType > 3);

            int duration;
            do {
                duration = readInteger("Consultation duration in minutes: ");
                if (duration <= 0)
                    cout << "Duration must be greater than zero.\n";
            } while (duration <= 0);

            string repeatAnswer;
            bool repeatPatient;
            while (true) {
                cout << "Is this a repeat patient? (y/n): ";
                getline(cin, repeatAnswer);
                if (!repeatAnswer.empty()) {
                    char answer = static_cast<char>(tolower(
                        static_cast<unsigned char>(repeatAnswer[0])));
                    if (answer == 'y' || answer == 'n') {
                        repeatPatient = answer == 'y';
                        break;
                    }
                }
                cout << "Please enter y or n.\n";
            }

            if (consultationType == 1) {
                bookings.push_back(unique_ptr<Consultation>(new GeneralConsult(
                    patientName, duration, repeatPatient)));
            } else if (consultationType == 2) {
                bookings.push_back(unique_ptr<Consultation>(new SpecialistConsult(
                    patientName, duration, repeatPatient)));
            } else {
                bookings.push_back(unique_ptr<Consultation>(new FollowUpConsult(
                    patientName, duration, repeatPatient)));
            }
        }

        BookingDesk desk;
        desk.printStatement(bookings);
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
