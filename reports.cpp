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

void viewMyBookings(const char customerName[])
{
    bool found = false;

    cout << "\n========== MY BOOKINGS ==========\n";

    for (int i = 0; i < bookingCount; i++)
    {
        if (strcmp(bookings[i].customerName, customerName) == 0 &&
            bookings[i].status == ACTIVE)
        {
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

    if (bookingIndex == -1)
    {
        cout << "\nBooking not found or it does not belong to you.\n";
        return;
    }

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

void occupancyReport()
{
    int totalBooked = 0;
    int totalFree = 0;

    cout << "\n========== OCCUPANCY REPORT ==========\n";

    if (showCount == 0)
    {
        cout << "No shows available.\n";
        return;
    }

    for (int i = 0; i < showCount; i++)
    {
        int freeSeats = countFreeSeats(i);
        int bookedSeats = ROWS * COLS - freeSeats;

        double percentage =
            (double)bookedSeats / (ROWS * COLS) * 100;

        cout << "\nShow ID: " << shows[i].id << endl;
        cout << "Booked seats: " << bookedSeats << endl;
        cout << "Free seats: " << freeSeats << endl;

        cout << "Occupancy: "
            << fixed << setprecision(2)
            << percentage << "%\n";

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

void revenueReport()
{
    double totalRevenue = 0;

    cout << "\n========== REVENUE REPORT ==========\n";

    for (int i = 0; i < movieCount; i++)
    {
        double movieRevenue = 0;

        for (int j = 0; j < bookingCount; j++)
        {
            if (bookings[j].status == ACTIVE)
            {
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
