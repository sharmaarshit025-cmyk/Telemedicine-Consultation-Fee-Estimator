# Telemedicine Consultation Fee Estimator

## 1. Introduction

The **Telemedicine Consultation Fee Estimator** is a console-based C++
project that calculates consultation charges for patients using an
online medical consultation service.

The user can enter details for multiple bookings, select a consultation
type, provide the consultation duration, and indicate whether the
patient is a repeat patient. The program calculates each booking's fee
and displays the grand total.

## 2. Project Objectives

-   Calculate fees for different types of telemedicine consultations.
-   Apply a platform charge to each booking.
-   Provide discounts to repeat patients.
-   Calculate fees for multiple bookings in one run.
-   Practise object-oriented programming concepts in C++.

## 3. Technologies Used

-   **Programming language:** C++
-   **Compiler:** GCC / MinGW (or another compatible C++ compiler)
-   **Editor:** Visual Studio Code (optional)

## 4. Consultation Types and Charges

The rates used in this project are:

  -----------------------------------------------------------------------
  Consultation             Base fee    Duration charge     Repeat-patient
  type                                                           discount
  -------------- ------------------ ------------------ ------------------
  General                   Rs. 300   Rs. 2 per minute                10%

  Specialist                Rs. 700   Rs. 5 per minute                10%

  Follow-up                 Rs. 200   Rs. 2 per minute                20%
  -----------------------------------------------------------------------

A platform charge of **Rs. 50** is added to each booking. The discount
is applied to the subtotal (base fee + duration charge + platform
charge) only when the patient is marked as a repeat patient.

These are sample rates defined in the program and can be changed in the
source code.

## 5. Main Features

-   Accepts between 1 and 50 bookings in one run.
-   Takes the patient's name.
-   Lets the user select General, Specialist, or Follow-up consultation.
-   Takes the consultation duration in minutes.
-   Asks whether the patient is a repeat patient.
-   Displays the fee components and final fee for each booking.
-   Calculates and displays the grand total for all bookings.
-   Uses exception handling for invalid inputs and fees.

## 6. C++ Concepts Used

1.  **Classes and objects:** The program uses classes to represent
    consultations and the booking desk.
2.  **Inheritance:** `GeneralConsult`, `SpecialistConsult`, and
    `FollowUpConsult` are derived from the base class `Consultation`.
3.  **Virtual function:** The base class declares `fee()` as a pure
    virtual function.
4.  **Function overriding:** Each derived class provides its own
    implementation of `fee()`.
5.  **Constant data member:** `platformCharge` is a `const` data member
    initialized by the base-class constructor.
6.  **Constructors:** Constructors initialize patient details, duration,
    base fee, and platform charge.
7.  **Base-class pointers:** An array of `Consultation*` stores objects
    of the three derived classes.
8.  **Exception handling:** `try`, `throw`, and `catch` handle invalid
    duration, invalid choices, and negative fees.

## 7. Fee Calculation

The program uses the following calculation:

``` text
Duration Charge = Consultation Duration × Rate per Minute

Subtotal = Base Fee + Duration Charge + Platform Charge

Final Fee = Subtotal - Discount
```

### Example

For a 30-minute General consultation for a repeat patient:

``` text
Base Fee          = Rs. 300
Duration Charge   = 30 × Rs. 2 = Rs. 60
Platform Charge   = Rs. 50
Subtotal          = Rs. 410
Discount          = 10% of Rs. 410 = Rs. 41
Final Fee         = Rs. 369
```

## 8. Project Files

A simple project folder can be arranged as follows:

``` text
Telemedicine-Project/
│
├── Telemedicine.cpp
├── README.md
└── .vscode/
    ├── tasks.json
    └── launch.json
```

The `.vscode` configuration files are optional and are used for building
or debugging through Visual Studio Code.

## 9. How to Compile and Run

Make sure a C++ compiler such as GCC is installed and available in your
terminal.

Open a terminal in the folder containing `Telemedicine.cpp`.

### Compile

``` bash
g++ Telemedicine.cpp -o Telemedicine.exe
```

### Run on Windows

``` powershell
.\Telemedicine.exe
```

If you use a different operating system, run the executable produced by
your compiler using that system's normal command.

## 10. Input Validation

The program checks that:

-   The number of bookings is between 1 and 50.
-   The consultation duration is greater than zero.
-   The consultation type is one of the available options (1, 2, or 3).
-   Repeat-patient input is either 1 (Yes) or 0 (No).
-   The base fee and platform charge are not negative.
-   The calculated final fee is not negative.

If an invalid value is entered, the program reports an error using
exception handling.

## 11. Future Improvements

Possible improvements include:

-   Saving booking details to a file.
-   Generating a printable fee receipt.
-   Adding appointment scheduling.
-   Storing patient and booking information in a database.
-   Creating a graphical user interface.

## 12. Conclusion

The Telemedicine Consultation Fee Estimator is a simple C++ academic
project for calculating fees for different online consultation types. It
demonstrates inheritance, virtual functions, function overriding,
constructors, constant data members, base-class pointers, and exception
handling through a practical console application.

------------------------------------------------------------------------

**Project:** Telemedicine Consultation Fee Estimator\
**Language:** C++
