// booking.cpp - seat map, booking and tickets (owner: M4)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - removed main(), the structs, the sample data, nextBookingId(), readInt() and
//     readNonEmptyText(): they are shared now, in data.cpp and utils.cpp
//   - removed findMovieById(): M3 has the same function in admin.cpp
//   - the price is read from the movie, not the show: our plan keeps it in Movie
//   - the seat map says O = Available, not 0: the whole team must use the same letter
//   - added saveAll() after a booking: the files must match the arrays
//   - moved runBookingFlow() to main.cpp: all the flows are there
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include "booking.h"
#include "admin.h"
#include "data.h"
#include "utils.h"
#include "fileio.h"
using namespace std;

// Finds a show by its id.
// Parameters: showId - the id to look for
// Returns: the place of the show in the array, or -1 if not found
int findShowIndexById(int showId)
{
    for (int i = 0; i < showCount; i++)
    {
        bool showIdMatches = shows[i].id == showId;

        if (showIdMatches == true)
        {
            int showPosition = i;
            return showPosition;
        }
    }

    return -1;
}

// Counts the free seats of one show.
// Parameters: showIndex - the place of the show in the array
// Returns: how many seats are free
int countFreeSeats(int showIndex)
{
    int freeCount = 0;

    // look at every seat: the outer loop moves by rows, the inner one by columns
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            char currentSeat = shows[showIndex].seats[row][col];
            bool currentSeatIsFree = currentSeat == FREE_SEAT;

            if (currentSeatIsFree == true)
            {
                freeCount = freeCount + 1;
            }
        }
    }

    return freeCount;
}

// Prints the seats of one show, with letters for rows and numbers for columns.
// Parameters: showIndex - the place of the show in the array
// Returns: nothing
void displaySeatMap(int showIndex)
{
    // a wrong place would read outside the array
    if (showIndex < 0 || showIndex >= showCount)
    {
        cout << "Cannot display the seat map: invalid show.\n";
        return;
    }

    cout << "\n                 SCREEN\n\n";
    cout << "       1 2 3 4 5 6 7 8\n";

    for (int row = 0; row < ROWS; row++)
    {
        // 'A' + 0 is A, 'A' + 1 is B ..., and static_cast changes the number back to a letter
        char rowLetter = static_cast<char>('A' + row);
        cout << "   " << rowLetter << "   ";

        for (int col = 0; col < COLS; col++)
        {
            char seatStatus = shows[showIndex].seats[row][col];
            cout << seatStatus << " ";
        }

        cout << "\n";
    }

    cout << "\nO = Available     X = Booked\n";   // CHANGED: was 0
}

// Checks that a seat is inside the hall.
// Parameters: row, col - what the customer typed, starting from 1
// Returns: true if both are in the range
bool isSeatValid(int row, int col)
{
    bool rowIsValid = false;
    bool columnIsValid = false;

    if (row >= 1 && row <= ROWS)
    {
        rowIsValid = true;
    }

    if (col >= 1 && col <= COLS)
    {
        columnIsValid = true;
    }

    if (rowIsValid == true && columnIsValid == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// Prints the ticket of one booking.
// Parameters: booking, movie, show - sent by const reference: not copied, and cannot be changed
// Returns: nothing
void printTicket(const Booking& booking, const Movie& movie, const Show& show)
{
    cout << "\n===============================================\n";
    cout << "                 CINEMA TICKET\n";
    cout << "===============================================\n";

    cout << "Booking ID : " << booking.id << "\n";
    cout << "Customer   : " << booking.customerName << "\n";
    cout << "Movie      : " << movie.title << "\n";
    cout << "Hall       : " << show.hall << "\n";

    // setw(2) and setfill('0') print 9:5 as 09:05
    cout << "Show time  : " << setfill('0') << setw(2) << show.hour
         << ":" << setw(2) << show.minute << setfill(' ') << "\n";

    cout << "Seats      : ";

    for (int i = 0; i < booking.numSeats; i++)
    {
        // the array starts from 0, so row 0, col 0 is printed as A1
        char rowLetter = static_cast<char>('A' + booking.seats[i].row);
        int seatNumber = booking.seats[i].col + 1;

        cout << rowLetter << seatNumber;

        // no comma after the last seat
        if (i < booking.numSeats - 1)
        {
            cout << ", ";
        }
    }

    cout << "\nTickets    : " << booking.numSeats << "\n";
    cout << fixed << setprecision(2);
    cout << "Total      : " << booking.totalPrice << " EGP\n";
    cout << "Status     : ";

    if (booking.status == ACTIVE)
    {
        cout << "Active" << "\n";
    }
    else
    {
        cout << "Cancelled" << "\n";
    }
    cout << "===============================================\n";
    cout << "             THANK YOU! ENJOY THE MOVIE\n";
    cout << "===============================================\n";
}

// Books seats in one show: choose the seats, see the price, confirm, then save.
// Nothing is changed in the arrays until the customer confirms.
// Parameters: showId - the show, customerName - who is booking
// Returns: true if the booking was made, false otherwise
bool bookSeats(int showId, const char customerName[])
{

    // STEP 1: check everything that could stop the booking
    bool bookingArrayIsFull = bookingCount >= MAX_BOOKINGS;

    if (bookingArrayIsFull == true)
    {
        cout << "The booking list is full. No more bookings can be stored.\n";
        return false;
    }

    int showIndex = findShowIndexById(showId);

    if (showIndex == -1)
    {
        cout << "There is no show with ID " << showId << ".\n";
        return false;
    }

    int movieIndex = findMovieById(shows[showIndex].movieId);

    if (movieIndex == -1)
    {
        cout << "The movie connected to this show could not be found.\n";
        return false;
    }

    int freeSeats = countFreeSeats(showIndex);

    if (freeSeats == 0)
    {
        cout << "Sorry, this show is fully booked.\n";
        return false;
    }

    // STEP 2: show the seats and ask how many tickets
    displaySeatMap(showIndex);

    int ticketCount = readInt("How many tickets do you need? ", 1, freeSeats);

    // STEP 3: choose the seats. They stay in this array and are not booked yet
    Seat selected[MAX_SEATS_PER_BOOKING];
    int selectedCount = 0;

    // continue below means: ask for the same seat again, without counting it
    while (selectedCount < ticketCount)
    {
        cout << "\nChoose seat " << selectedCount + 1 << " of " << ticketCount << ":\n";

        int row = readInt("Row (1-5): ", 1, ROWS);
        int col = readInt("Column (1-8): ", 1, COLS);

        if (!isSeatValid(row, col))
        {
            cout << "Those seat coordinates are outside the cinema. Try again.\n";
            continue;
        }

        // the customer counts from 1, but arrays start from 0
        int arrayRow = row - 1;
        int arrayCol = col - 1;

        char selectedSeatStatus = shows[showIndex].seats[arrayRow][arrayCol];
        bool seatIsAlreadyBooked = selectedSeatStatus == BOOKED_SEAT;

        if (seatIsAlreadyBooked == true)
        {
            cout << "That seat is already booked. Please choose another seat.\n";
            continue;
        }

        // compare with the seats already chosen in this booking
        bool duplicate = false;

        for (int i = 0; i < selectedCount; i++)
        {
            bool sameRow = selected[i].row == arrayRow;
            bool sameColumn = selected[i].col == arrayCol;

            if (sameRow == true && sameColumn == true)
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            cout << "You have already selected that seat. Choose a different one.\n";
            continue;
        }

        // the seat is good, so keep it
        selected[selectedCount].row = arrayRow;
        selected[selectedCount].col = arrayCol;
        selectedCount = selectedCount + 1;

        cout << "Seat " << static_cast<char>('A' + arrayRow)
             << col << " added to your selection.\n";
    }

    // STEP 4: find the price, with 10% off for 4 tickets or more
    double ticketPrice = movies[movieIndex].ticketPrice;   // CHANGED: the price is in Movie
    double subtotal = ticketPrice * ticketCount;
    double discount = 0.0;

    if (ticketCount >= 4)
    {
        double discountRate = 0.10;
        discount = subtotal * discountRate;
    }

    double finalTotal = subtotal;
    finalTotal = finalTotal - discount;

    // STEP 5: show the checkout and ask the customer to confirm
    cout << "\n================ CHECKOUT ================\n";
    cout << "Customer       : " << customerName << "\n";
    cout << "Movie          : " << movies[movieIndex].title << "\n";
    cout << "Show ID        : " << shows[showIndex].id << "\n";
    cout << "Number of seats: " << ticketCount << "\n";

    cout << "Selected seats : ";
    // print the seats like A1, A2
    for (int i = 0; i < selectedCount; i++)
    {
        cout << static_cast<char>('A' + selected[i].row)
             << selected[i].col + 1;

        if (i < selectedCount - 1)
        {
            cout << ", ";
        }
    }

    cout << "\n";
    cout << fixed << setprecision(2);
    cout << "Ticket price   : " << ticketPrice << " EGP\n";   // CHANGED: the price is in Movie
    cout << "Subtotal       : " << subtotal << " EGP\n";
    cout << "Discount       : " << discount << " EGP\n";
    cout << "FINAL TOTAL    : " << finalTotal << " EGP\n";
    cout << "==========================================\n";

    // leaving here changes nothing, because no seat was marked yet
    int confirm = readInt("1. Confirm booking\n2. Cancel booking\nChoose: ", 1, 2);

    bool customerConfirmedBooking = confirm == 1;

    if (customerConfirmedBooking == false)
    {
        cout << "Booking cancelled. No seats have been reserved.\n";
        return false;
    }

    // STEP 6: check every seat again before marking any of them, so we never book only some
    for (int i = 0; i < selectedCount; i++)
    {
        int row = selected[i].row;
        int col = selected[i].col;

        char currentSeatStatus = shows[showIndex].seats[row][col];
        bool thisSeatIsStillFree = currentSeatStatus == FREE_SEAT;

        if (thisSeatIsStillFree == false)
        {
            cout << "One of your selected seats is no longer available.\n";
            cout << "No seats were booked. Please start again.\n";
            return false;
        }
    }

    // STEP 7: fill the new booking. {} starts everything with 0
    Booking newBooking = {};
    int newBookingId = nextBookingId();
    newBooking.id = newBookingId;

    // strncpy never writes more than the size, and '\0' ends the text
    strncpy(newBooking.customerName, customerName, NAME_SIZE - 1);
    newBooking.customerName[NAME_SIZE - 1] = '\0';

    newBooking.showId = showId;
    newBooking.numSeats = ticketCount;
    newBooking.totalPrice = finalTotal;
    newBooking.status = ACTIVE;

    for (int i = 0; i < selectedCount; i++)
    {
        newBooking.seats[i] = selected[i];
    }

    // STEP 8: add the booking to the array, and mark its seats as booked
    bookings[bookingCount] = newBooking;

    for (int i = 0; i < selectedCount; i++)
    {
        int row = selected[i].row;
        int col = selected[i].col;
        shows[showIndex].seats[row][col] = BOOKED_SEAT;
    }

    bookingCount = bookingCount + 1;
    saveAll();   // CHANGED: added, keeps the files up to date

    cout << "\nBooking confirmed successfully!\n";

    // the new booking is the last one, so its place is bookingCount - 1
    printTicket(bookings[bookingCount - 1], movies[movieIndex], shows[showIndex]);

    return true;
}

// Prints the tickets of the customer's active bookings.
// Parameters: customerName - the customer who logged in
// Returns: nothing
void viewCustomerBookings(const char customerName[])
{
    bool found = false;

    cout << "\n========== YOUR BOOKINGS ==========\n";

    for (int i = 0; i < bookingCount; i++)
    {
        // strcmp gives 0 when the two names are the same
        bool customerNameMatches = strcmp(bookings[i].customerName, customerName) == 0;
        bool bookingIsActive = bookings[i].status == ACTIVE;

        if (customerNameMatches == true && bookingIsActive == true)
        {
            found = true;

            // booking -> show -> movie: each one saves the id of the next one
            int showIndex = findShowIndexById(bookings[i].showId);
            if (showIndex == -1)
            {
                continue;
            }

            int movieIndex = findMovieById(shows[showIndex].movieId);
            if (movieIndex == -1)
            {
                continue;
            }

            printTicket(bookings[i], movies[movieIndex], shows[showIndex]);
        }
    }

    if (!found)
    {
        cout << "You do not have any active bookings yet.\n";
    }
}

// Prints every show with its movie, hall, time, price and free seats.
// Parameters: none
// Returns: nothing
void displayShows()
{
    cout << "\n================ AVAILABLE SHOWS ================\n";

    for (int i = 0; i < showCount; i++)
    {
        // the show has only the movie's id, so find the movie to print its title and price
        int movieIdForThisShow = shows[i].movieId;
        int movieIndex = findMovieById(movieIdForThisShow);

        if (movieIndex == -1)
        {
            continue;
        }

        cout << "Show ID: " << shows[i].id
             << " | Movie: " << movies[movieIndex].title
             << " | Hall: " << shows[i].hall
             << " | Time: " << setfill('0') << setw(2) << shows[i].hour
             << ":" << setw(2) << shows[i].minute << setfill(' ')
             << " | Price: " << fixed << setprecision(2) << movies[movieIndex].ticketPrice << " EGP"   // CHANGED: the price is in Movie
             << " | Free seats: " << countFreeSeats(i)
             << "\n";
    }

    cout << "==================================================\n";
}
