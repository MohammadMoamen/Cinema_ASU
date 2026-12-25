// reports.cpp - my bookings, cancel and reports (owner: M6)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - removed main() and its test menu: main.cpp has the real menus
//   - added saveAll() after a cancel: the files must match the arrays
//   - moved runCancelFlow() and runReportsMenu() to main.cpp: all the flows are there
#include <iostream>
#include <iomanip>
#include <cstring>
#include "reports.h"
#include "admin.h"
#include "booking.h"
#include "data.h"
#include "fileio.h"
using namespace std;

// VIEW MY BOOKINGS

// Prints the tickets of the customer's active bookings.
// Parameters: customerName - the customer who logged in
// Returns: nothing
void viewMyBookings(const char customerName[])
{
    bool found = false;

    cout << "\n========== MY BOOKINGS ==========\n";

    for (int i = 0; i < bookingCount; i++)
    {
        // strcmp gives 0 when the two names are the same
        if (strcmp(bookings[i].customerName, customerName) == 0 &&
            bookings[i].status == ACTIVE)
        {
            // booking -> show -> movie: each one saves the id of the next one
            int showIndex =
                findShowIndexById(bookings[i].showId);

            if (showIndex == -1)
                continue;

            int movieIndex =
                findMovieById(shows[showIndex].movieId);

            if (movieIndex == -1)
                continue;

            printTicket(bookings[i],
                movies[movieIndex],
                shows[showIndex]);

            found = true;
        }
    }

    if (!found)
        cout << "You have no active bookings.\n";
}

//  CANCEL BOOKING

// Cancels one booking and makes its seats free.
// Parameters: customerName - the customer who logged in, bookingId - the booking to cancel
// Returns: nothing
void cancelBooking(const char customerName[], int bookingId)
{
    int bookingIndex = -1;

    // Find booking using its ID and customer name
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].id == bookingId &&
            strcmp(bookings[i].customerName, customerName) == 0)
        {
            bookingIndex = i;
            break;
        }
    }

    // still -1 means the id is wrong, or the booking belongs to someone else
    if (bookingIndex == -1)
    {
        cout << "\nBooking not found or it does not belong to you.\n";
        return;
    }

    // its seats may belong to a new customer now, so it must not be cancelled twice
    if (bookings[bookingIndex].status == CANCELLED)
    {
        cout << "\nThis booking has already been cancelled.\n";
        return;
    }

    // Find the show connected to this booking
    int showIndex =
        findShowIndexById(bookings[bookingIndex].showId);

    if (showIndex == -1)
    {
        cout << "\nShow not found.\n";
        return;
    }

    // Release the booked seats
    for (int i = 0; i < bookings[bookingIndex].numSeats; i++)
    {
        int row = bookings[bookingIndex].seats[i].row;
        int col = bookings[bookingIndex].seats[i].col;

        if (row >= 0 && row < ROWS &&
            col >= 0 && col < COLS)
        {
            shows[showIndex].seats[row][col] = FREE_SEAT;
        }
    }

    // Change booking status
    bookings[bookingIndex].status = CANCELLED;
    saveAll();   // CHANGED: added, keeps the files up to date

    cout << "\nBooking cancelled successfully!\n";
    cout << "Booking ID: " << bookingId << endl;
    cout << "Seats are now available again.\n";
}

//  OCCUPANCY REPORT

// Prints how many seats are booked in each show, then in all the shows.
// Parameters: none
// Returns: nothing
void occupancyReport()
{
    int totalBooked = 0;
    int totalFree = 0;

    cout << "\n========== OCCUPANCY REPORT ==========\n";

    // also stops us from dividing by 0 below
    if (showCount == 0)
    {
        cout << "No shows available.\n";
        return;
    }

    for (int i = 0; i < showCount; i++)
    {
        // M4's function counts the free seats, and the rest are booked
        int freeSeats = countFreeSeats(i);
        int bookedSeats = ROWS * COLS - freeSeats;

        // (double) is needed: dividing two ints drops the part after the dot
        double percentage =
            (double)bookedSeats / (ROWS * COLS) * 100;

        cout << "\nShow ID: " << shows[i].id << endl;
        cout << "Booked seats: " << bookedSeats << endl;
        cout << "Free seats: " << freeSeats << endl;

        cout << "Occupancy: "
            << fixed << setprecision(2)
            << percentage << "%\n";

        // add this show to the totals
        totalBooked += bookedSeats;
        totalFree += freeSeats;
    }

    double overallPercentage =
        (double)totalBooked /
        (showCount * ROWS * COLS) * 100;

    cout << "\n---------- OVERALL REPORT ----------\n";
    cout << "Total booked seats: " << totalBooked << endl;
    cout << "Total free seats: " << totalFree << endl;

    cout << "Overall occupancy: "
        << fixed << setprecision(2)
        << overallPercentage << "%\n";
}

//  REVENUE REPORT

// Prints the money of each movie, then the total. Cancelled bookings are not counted.
// Parameters: none
// Returns: nothing
void revenueReport()
{
    double totalRevenue = 0;

    cout << "\n========== REVENUE REPORT ==========\n";

    for (int i = 0; i < movieCount; i++)
    {
        // for each movie, look at all the bookings and add the ones that belong to it
        double movieRevenue = 0;

        for (int j = 0; j < bookingCount; j++)
        {
            if (bookings[j].status == ACTIVE)
            {
                // a booking does not save its movie, so we get it from the show
                int showIndex =
                    findShowIndexById(bookings[j].showId);

                if (showIndex == -1)
                    continue;

                if (shows[showIndex].movieId == movies[i].id)
                {
                    movieRevenue += bookings[j].totalPrice;
                }
            }
        }

        cout << "\nMovie: " << movies[i].title << endl;

        cout << "Revenue: "
            << fixed << setprecision(2)
            << movieRevenue << " EGP\n";

        totalRevenue += movieRevenue;
    }

    cout << "\n---------- TOTAL REVENUE ----------\n";

    cout << "Total revenue: "
        << fixed << setprecision(2)
        << totalRevenue << " EGP\n";
}
