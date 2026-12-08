
#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
using namespace std;

class Consultation {
protected:
    string name;
    int duration;
    int repeatPatient;
    double baseFee;
    const double platformCharge;

public:
    Consultation(string n, int d, int r, double b)
        : name(n), duration(d), repeatPatient(r),
          baseFee(b), platformCharge(50) {

        if (duration <= 0)
            throw invalid_argument("Invalid consultation duration!");

        if (baseFee < 0 || platformCharge < 0)
            throw invalid_argument("Negative fee is not allowed!");
    }

    string getName() {
        return name;
    }

    
    virtual double fee() = 0;

    virtual ~Consultation() {}
};

class GeneralConsult : public Consultation {
public:
    GeneralConsult(string n, int d, int r)
        : Consultation(n, d, r, 300) {}

    double fee() override {

        double durationCharge = duration * 2;
        double subtotal = baseFee + durationCharge
                          + platformCharge;

        double discount = 0;

        if (repeatPatient == 1)
            discount = subtotal * 0.10;

        double total = subtotal - discount;

        if (total < 0)
            throw invalid_argument("Negative fee!");

        cout << "\nConsultation Type: General";
        cout << "\nBase Fee: Rs. " << baseFee;
        cout << "\nDuration Charge: Rs. " << durationCharge;
        cout << "\nPlatform Charge: Rs. " << platformCharge;
        cout << "\nDiscount: Rs. " << discount;

        return total;
    }
};

class SpecialistConsult : public Consultation {
public:
    SpecialistConsult(string n, int d, int r)
        : Consultation(n, d, r, 700) {}

    double fee() override {

        double durationCharge = duration * 5;
        double subtotal = baseFee + durationCharge
                          + platformCharge;

        double discount = 0;

        if (repeatPatient == 1)
            discount = subtotal * 0.10;

        double total = subtotal - discount;

        if (total < 0)
            throw invalid_argument("Negative fee!");

        cout << "\nConsultation Type: Specialist";
        cout << "\nBase Fee: Rs. " << baseFee;
        cout << "\nDuration Charge: Rs. " << durationCharge;
        cout << "\nPlatform Charge: Rs. " << platformCharge;
        cout << "\nDiscount: Rs. " << discount;

        return total;
    }
};

class FollowUpConsult : public Consultation {
public:
    FollowUpConsult(string n, int d, int r)
        : Consultation(n, d, r, 200) {}

    double fee() override {

        double durationCharge = duration * 2;
        double subtotal = baseFee + durationCharge
                          + platformCharge;

        double discount = 0;

        if (repeatPatient == 1)
            discount = subtotal * 0.20;

        double total = subtotal - discount;

        if (total < 0)
            throw invalid_argument("Negative fee!");

        cout << "\nConsultation Type: Follow-up";
        cout << "\nBase Fee: Rs. " << baseFee;
        cout << "\nDuration Charge: Rs. " << durationCharge;
        cout << "\nPlatform Charge: Rs. " << platformCharge;
        cout << "\nDiscount: Rs. " << discount;

        return total;
    }
};

class BookingDesk {
public:

    void printStatement(Consultation* bookings[], int n) {

        double grandTotal = 0;

        cout << fixed << setprecision(2);

        cout << "\n\n========== FEE ESTIMATION ==========\n";

        for (int i = 0; i < n; i++) {

            cout << "\nBooking Number: " << i + 1;
            cout << "\nPatient Name: "
                 << bookings[i]->getName();

            cout << "\n-----------------------------------";

            // Calling fee through base-class pointer
            double amount = bookings[i]->fee();

            cout << "\nFinal Payable Fee: Rs. " << amount;

            cout << "\n-----------------------------------\n";

            grandTotal = grandTotal + amount;
        }

        cout << "\nTotal Bookings: " << n;
        cout << "\nGrand Total: Rs. " << grandTotal;

        cout << "\n===================================\n";
    }
};


int main() {
    Consultation* bookings[50] = {NULL};

    int n, count = 0;

    try {

        cout << "====================================\n";
        cout << "  TELEMEDICINE FEE ESTIMATOR\n";
        cout << "====================================\n";

        cout << "\nEnter number of bookings (1-50): ";
        cin >> n;

        if (cin.fail() || n < 1 || n > 50)
            throw invalid_argument("Invalid number of bookings!");

        for (int i = 0; i < n; i++) {

            string name;
            int duration, type, repeat;

            cout << "\n---------- Booking "
                 << i + 1 << " ----------\n";

            cout << "Enter Patient Name: ";
            cin >> ws;
            getline(cin, name);

            cout << "\nSelect Consultation Type:\n";
            cout << "1. General Consultation\n";
            cout << "2. Specialist Consultation\n";
            cout << "3. Follow-up Consultation\n";

            cout << "Enter Choice: ";
            cin >> type;

            if (cin.fail())
                throw invalid_argument("Invalid choice!");

            cout << "Enter Duration in Minutes: ";
            cin >> duration;

            if (cin.fail())
                throw invalid_argument("Invalid duration!");

            cout << "Repeat Patient? (1=Yes, 0=No): ";
            cin >> repeat;

            if (cin.fail() || (repeat != 0 && repeat != 1))
                throw invalid_argument("Enter 1 or 0!");

            if (type == 1) {
                bookings[count] =
                    new GeneralConsult(name, duration, repeat);
            }
            else if (type == 2) {
                bookings[count] =
                    new SpecialistConsult(name, duration, repeat);
            }
            else if (type == 3) {
                bookings[count] =
                    new FollowUpConsult(name, duration, repeat);
            }
            else {
                throw invalid_argument("Invalid consultation type!");
            }

            count++;
        }

        
        BookingDesk desk;
        desk.printStatement(bookings, count);

    }

    catch (const exception& e) {
        cout << "\nERROR: " << e.what() << endl;
    }

    for (int i = 0; i < count; i++) {
        delete bookings[i];
    }

    return 0;
}
