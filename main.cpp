// main.cpp - ASU CINEMA SYSTEM
// SHARED FILE - RULES:
//   * Edit ONLY your own block (look for your banner: "Mx: ... (owner: Mx)").
//   * Do NOT change the prototypes below - changes need a team vote.
//   * No file I/O in this file (the bonus lives in fileio.cpp).
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - M2: nothing edited, only moved here
//   - M3: option 5 opens M6's reports: M3's menu had no way to reach them
//   - M3: "Save to files" is removed: the program saves by itself after every change
//   - M4: nothing edited, only moved here
//   - M6: nothing edited, only moved here
//   - M5: options 3 and 4 call the real M4 and M6 flows: they were only messages
#include <iostream>
#include <iomanip>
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

// Starts the program: fills the arrays, then opens the start menu
// Parameters: none
// Returns: 0 when the program ends
int main() {

    cout << fixed << setprecision(2);        // print all prices like 80.00
    preloadData();
    runStartMenu();
    cout << "Goodbye!" << endl;
    return 0;

}

// Shows the first menu until the user chooses Exit
// Parameters: none
// Returns: nothing
void runStartMenu() {
    char name[NAME_SIZE];
    while (true) {
        printHeader("ASU CINEMA SYSTEM");
        cout << "1. Admin" << endl << "2. Customer" << endl << "0. Exit" << endl;
        int choice = readInt("Choice: ", 0, 2);
        if (choice == 0) break;
        if (choice == 1 && runAdminLogin()) runAdminSession();
        if (choice == 2 && runCustomerEntry(name)) runCustomerSession(name);   // M2 fills the name
    }
}


// ===================== M2: login and sign-up flow (owner: M2) =====================

// Gives the admin 3 tries to log in.
// Parameters: none
// Returns: true after a correct log in, false after 3 wrong tries
bool runAdminLogin()
{
    const int MAX_TRIES = 3;

    cout << "\n--- Admin log in ---\n";
    for (int tries = 1; tries <= MAX_TRIES; tries++)
    {
        if (adminLogin())
        {
            cout << "Welcome, admin!\n";
            return true;
        }
        cout << "Wrong name or password. Tries left: " << MAX_TRIES - tries << endl;
    }

    cout << "Going back to the start menu.\n";
    return false;
}

// Runs the customer sub-menu: Log in / Sign up / Back.
// After a sign up the menu is shown again, so the new customer can log in.
// Parameters: name - filled with the customer's name after a correct log in
// Returns: true if the customer logged in, false if they chose Back
bool runCustomerEntry(char name[])
{
    int choice;

    do
    {
        cout << "\n--- Customer ---\n1. Log in\n2. Sign up\n0. Back\nChoice: ";
        choice = readInt(0, 2);

        switch (choice)
        {
        case 1:
            if (customerLogin(name))
            {
                cout << "Welcome, " << name << "!\n";
                return true;
            }
            cout << "Wrong name or password.\n";
            break;
        case 2:
            if (customerSignUp())
                cout << "Account created. You can log in now.\n";
            break;
        }
    } while (choice != 0);

    return false;
}


// ===================== M3: admin session (owner: M3) =====================

// Shows the admin menu until the admin logs out.
// Parameters: none
// Returns: nothing
void runAdminSession() {
    while (true) {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add movie\n";
        cout << "2. Add show\n";
        cout << "3. View movies and shows (test)\n";
        cout << "4. View seat map (test)\n";
        cout << "5. Reports\n";                          // CHANGED: was "Save to files (bonus)"
        cout << "0. Log out\n";
        int choice = readInt("Choose: ", 0, 5);

        if (choice == 1) addMovie();
        else if (choice == 2) addShow();
        else if (choice == 3) viewMoviesAndShows();
        else if (choice == 4) printSeatMap();
        else if (choice == 5) runReportsMenu();         // CHANGED: was saveMoviesAndShows()
        else {
            cout << "Logged out.\n";
            return;
        }
    }
}


// ===================== M4: booking flow (owner: M4) =====================

// Shows the booking menu until the customer leaves it.
// Parameters: customerName - the customer who logged in
// Returns: nothing
void runBookingFlow(const char customerName[])
{
    while (true)
    {
        cout << "\n========== CINEMA BOOKING MENU ==========\n";
        cout << "Customer: " << customerName << "\n";
        cout << "1. View movies and shows\n";
        cout << "2. Book seats\n";
        cout << "3. View my bookings\n";
        cout << "0. Exit booking menu\n";

        int choice = readInt("Choose an option: ", 0, 3);

        bool customerChoseToExit = choice == 0;

        if (customerChoseToExit == true)
        {
            cout << "Leaving the booking menu. Goodbye, " << customerName << "!\n";
            return;
        }
        else if (choice == 1)
        {
            displayShows();
        }
        else if (choice == 2)
        {
            displayShows();

            if (showCount == 0)
            {
                cout << "There are no shows available.\n";
                continue;
            }

            int selectedShowId = readInt("Enter the Show ID you want to book: ", 1, 1000000);
            bookSeats(selectedShowId, customerName);
        }
        else if (choice == 3)
        {
            viewCustomerBookings(customerName);
        }
    }
}


// ===================== M5: customer session (owner: M5) =====================

// Customer menu loop: Browse, Search, Book, Cancel, Log out.
void runCustomerSession(const char name[])
{
    int choice;
    do
    {
        cout << "\n--- Customer menu (" << name << ") ---\n";
        cout << "1. Browse movies & shows\n";
        cout << "2. Search\n";
        cout << "3. Book seats\n";
        cout << "4. Cancel booking\n";
        cout << "0. Log out\n";
        cout << "Choice: ";
        choice = readInt(0, 4);

        switch (choice)
        {
        case 1: viewMoviesAndShows(); break;
        case 2: searchMovie(); break;
        case 3: runBookingFlow(name); break;    // CHANGED: was a message
        case 4: runCancelFlow(name); break;     // CHANGED: was a message
        }
    } while (choice != 0);
}


// ===================== M6: cancellation and reports (owner: M6) =====================

// Shows the customer's bookings, asks for a booking id and cancels it.
// Parameters: customerName - the customer who logged in
// Returns: nothing
void runCancelFlow(const char customerName[])
{
    cout << "\n========== CANCEL BOOKING ==========\n";

    viewMyBookings(customerName);

    cout << "\nEnter 0 to return to the customer menu.\n";

    int bookingId = readInt(0, 1000000);

    if (bookingId == 0)
        return;

    cancelBooking(customerName, bookingId);
}

// Shows the reports menu until the admin goes back.
// Parameters: none
// Returns: nothing
void runReportsMenu()
{
    int choice;

    do
    {
        cout << "\n========== REPORTS MENU ==========\n";
        cout << "1. Occupancy Report\n";
        cout << "2. Revenue Report\n";
        cout << "0. Back\n";

        choice = readInt(0, 2);

        switch (choice)
        {
        case 1:
            occupancyReport();
            break;

        case 2:
            revenueReport();
            break;

        case 0:
            cout << "Returning to previous menu...\n";
            break;
        }

    } while (choice != 0);
}
