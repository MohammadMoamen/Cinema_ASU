// main.cpp - ASU CINEMA SYSTEM (CSE141)
//
// SHARED FILE - RULES:
//   * Edit ONLY your own block (look for your banner: "Mx: ... (owner: Mx)").
//   * Do NOT change the prototypes below - changes need a team vote.
//   * No file I/O in this file (the bonus lives in fileio.cpp).
#include <iostream>
#include "data.h"
#include "utils.h"
#include "auth.h"
#include "admin.h"
#include "booking.h"
#include "customer.h"
#include "reports.h"
using namespace std;

// ---------- Flow functions (FROZEN prototypes) ----------
bool runAdminLogin();                       // M2
bool runCustomerEntry(char name[]);         // M2
void runAdminSession();                     // M3
void runBookingFlow(const char name[]);     // M4
void runCustomerSession(const char name[]); // M5
void runCancelFlow(const char name[]);      // M6
void runReportsMenu();                      // M6
void runStartMenu();                        // M1


// ===================== M1: start menu and main (owner: M1) =====================

// Program entry point: loads data, shows the start menu, says goodbye.
// Returns: 0 when the program ends normally.
int main() {
    preloadData();
    runStartMenu();
    cout << "Goodbye!\n";
    return 0;
}

// Shows the first menu (Admin / Customer / Exit) until the user picks Exit.
// Parameters: none. Returns: nothing.
void runStartMenu() {
    int choice = -1;
    while (choice != 0) {
        printHeader("ASU CINEMA SYSTEM");
        cout << "1. Admin\n";
        cout << "2. Customer\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        choice = readInt(0, 2);

        if (choice == 1) {
            if (runAdminLogin()) {
                runAdminSession();
            }
        } else if (choice == 2) {
            char name[NAME_LEN];
            if (runCustomerEntry(name)) {
                runCustomerSession(name);
            }
        }
    }
}


// ===================== M2: login and sign-up flow (owner: M2) =====================

// Asks the admin to log in (uses adminLogin from auth.cpp).
// Parameters: none. Returns: true if the admin logged in.
bool runAdminLogin() {
    cout << "TODO: runAdminLogin (M2)\n";
    return adminLogin();
}

// Lets a customer log in or sign up (uses customerLogin / customerSignUp).
// Parameters: name - receives the customer's name on success.
// Returns: true if the customer is now logged in.
bool runCustomerEntry(char name[]) {
    cout << "TODO: runCustomerEntry (M2) - login / sign-up menu\n";
    return customerLogin(name);
}


// ===================== M3: admin session (owner: M3) =====================

// Shows the admin menu until the admin logs out.
// Parameters: none. Returns: nothing.
void runAdminSession() {
    int choice = -1;
    while (choice != 0) {
        printHeader("ADMIN MENU");
        cout << "TODO: runAdminSession (M3)\n";
        cout << "1. Add movie\n";
        cout << "2. Add show\n";
        cout << "3. Reports\n";
        cout << "0. Log out\n";
        cout << "Choice: ";
        choice = readInt(0, 3);

        if (choice == 1) {
            addMovie();
        } else if (choice == 2) {
            addShow();
        } else if (choice == 3) {
            runReportsMenu();
        }
    }
}


// ===================== M4: booking flow (owner: M4) =====================

// Lets the customer choose a show, see the seat map and book seats.
// Parameters: name - the logged-in customer. Returns: nothing.
void runBookingFlow(const char name[]) {
    cout << "TODO: runBookingFlow (M4)\n";
    (void)name;   // unused until implemented
}


// ===================== M5: customer session (owner: M5) =====================

// Shows the customer menu until the customer logs out.
// Parameters: name - the logged-in customer. Returns: nothing.
void runCustomerSession(const char name[]) {
    int choice = -1;
    while (choice != 0) {
        printHeader("CUSTOMER MENU");
        cout << "TODO: runCustomerSession (M5) - logged in as " << name << "\n";
        cout << "1. View movies and shows\n";
        cout << "2. Search movie\n";
        cout << "3. Book tickets\n";
        cout << "4. My bookings\n";
        cout << "5. Cancel booking\n";
        cout << "0. Log out\n";
        cout << "Choice: ";
        choice = readInt(0, 5);

        if (choice == 1) {
            viewMoviesAndShows();
        } else if (choice == 2) {
            searchMovie();
        } else if (choice == 3) {
            runBookingFlow(name);
        } else if (choice == 4) {
            viewMyBookings(name);
        } else if (choice == 5) {
            runCancelFlow(name);
        }
    }
}


// ===================== M6: cancellation and reports (owner: M6) =====================

// Shows the customer's bookings, asks for a booking id and cancels it.
// Parameters: name - the logged-in customer. Returns: nothing.
void runCancelFlow(const char name[]) {
    cout << "TODO: runCancelFlow (M6)\n";
    (void)name;   // unused until implemented
}

// Shows the admin reports menu (occupancy, revenue).
// Parameters: none. Returns: nothing.
void runReportsMenu() {
    cout << "TODO: runReportsMenu (M6)\n";
}
