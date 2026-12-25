// fileio.cpp - BONUS: save and load the data
// The data is saved after every change, and loaded when the program starts.
// Files: movies.txt, shows.txt, users.txt, bookings.txt (beside the program)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - moved M3's save and load functions here: file I/O must stay out of main.cpp
//   - the price is saved with the movie, not the show: our plan keeps it in Movie
//   - title and genre are read as char arrays: no strings inside our structs
//   - M3's "Saved" and "Loaded" messages are off: it saves after every change,
//     and loadAll() prints one message when all the files are fine
//   - loading stops if a file is damaged: a wrong count would write outside the arrays
#include <iostream>
#include <fstream>
#include <iomanip>
#include "fileio.h"
#include "admin.h"
#include "booking.h"
#include "data.h"
using namespace std;

// ===================== M3: movies and shows =====================

// Each value is written on its own line, so reading back is easy.
void saveMoviesAndShows() {
    // ofstream writes to a file. It creates the file, or replaces the old one
    ofstream mf("movies.txt");
    // the count is written first, so loading knows how many movies to read
    mf << movieCount << "\n";
    for (int i = 0; i < movieCount; i++) {
        mf << movies[i].id << "\n"
           << movies[i].title << "\n"
           << movies[i].genre << "\n"
           << movies[i].duration << "\n"
           << movies[i].ticketPrice << "\n";       // CHANGED: the price is in Movie
    }
    mf.close();

    // the same for the shows, with 5 lines for the seats of each one
    ofstream sf("shows.txt");
    sf << showCount << "\n";
    for (int i = 0; i < showCount; i++) {
        sf << shows[i].id << " " << shows[i].movieId << " " << shows[i].hall << " "
           << shows[i].hour << " " << shows[i].minute << "\n";   // CHANGED: no price here
        for (int r = 0; r < ROWS; r++) {          // seat map: one row per line
            for (int c = 0; c < COLS; c++) {
                sf << shows[i].seats[r][c];
            }
            sf << "\n";
        }
    }
    sf.close();
    // CHANGED: message off, it saves after every change
    // cout << "Saved " << movieCount << " movies and " << showCount << " shows.\n";
}

// Reads movies.txt and shows.txt back into the arrays, in the same order they were written.
// Parameters: none
// Returns: false if a file is missing or damaged
bool loadMoviesAndShows() {
    // ifstream reads from a file
    ifstream mf("movies.txt");
    ifstream sf("shows.txt");
    if (!mf || !sf) return false;      // files don't exist yet

    mf >> movieCount;
    if (movieCount < 1 || movieCount > MAX_MOVIES) return false;   // CHANGED: added, empty or damaged file
    for (int i = 0; i < movieCount; i++) {
        mf >> movies[i].id;
        mf.ignore();                    // skip the end of the line
        // getline is needed because titles have spaces
        mf.getline(movies[i].title, NAME_SIZE);     // CHANGED: title is a char array
        mf.getline(movies[i].genre, GENRE_SIZE);    // CHANGED: genre is a char array
        mf >> movies[i].duration >> movies[i].ticketPrice;   // CHANGED: the price is in Movie
    }

    sf >> showCount;
    if (showCount < 0 || showCount > MAX_SHOWS) return false;      // CHANGED: added, damaged file
    for (int i = 0; i < showCount; i++) {
        sf >> shows[i].id >> shows[i].movieId >> shows[i].hall
           >> shows[i].hour >> shows[i].minute;   // CHANGED: no price here
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                // >> skips the end of each line, so we read 40 letters one by one
                sf >> shows[i].seats[r][c];
            }
        }
    }
    // a stream becomes false if it could not read something
    if (!mf || !sf) return false;      // CHANGED: added, the file ended too early
    // CHANGED: message off, loadAll() prints it
    // cout << "Loaded " << movieCount << " movies and " << showCount << " shows.\n";
    return true;
}

// ===================== M1: users and bookings =====================

// Saves the users array to users.txt
// Parameters: none
// Returns: nothing
void saveUsers() {
    ofstream f("users.txt");
    f << userCount << endl;
    for (int i = 0; i < userCount; i++) {
        f << users[i].id << " " << users[i].role << endl;          // role is 0 for admin, 1 for customer
        f << users[i].name << endl << users[i].password << endl;
    }
}

// Loads the users array from users.txt
// Parameters: none
// Returns: false if the file is missing or damaged
bool loadUsers() {
    ifstream f("users.txt");
    f >> userCount;
    if (!f || userCount < 1 || userCount > MAX_USERS) return false;
    for (int i = 0; i < userCount; i++) {
        // role is saved as a number. We cannot read straight into an enum, so we use an int
        int role;
        f >> users[i].id >> role;
        f.ignore();                                                // skip the end of the line
        f.getline(users[i].name, NAME_SIZE);
        f.getline(users[i].password, PASSWORD_SIZE);
        if (role == ADMIN) users[i].role = ADMIN;
        else users[i].role = CUSTOMER;
    }
    return !f.fail();
}

// Saves the bookings array to bookings.txt
// Parameters: none
// Returns: nothing
void saveBookings() {
    ofstream f("bookings.txt");
    // fixed and setprecision(2) write prices like 80.00
    f << bookingCount << endl << fixed << setprecision(2);
    for (int i = 0; i < bookingCount; i++) {
        // 3 lines for each booking: its numbers, the customer's name, then row and col of each seat
        f << bookings[i].id << " " << bookings[i].showId << " " << bookings[i].status << " ";
        f << bookings[i].totalPrice << " " << bookings[i].numSeats << endl;
        f << bookings[i].customerName << endl;
        for (int j = 0; j < bookings[i].numSeats; j++) f << bookings[i].seats[j].row << " " << bookings[i].seats[j].col << " ";
        f << endl;
    }
}

// Loads the bookings array from bookings.txt
// Parameters: none
// Returns: false if the file is missing or damaged
bool loadBookings() {
    ifstream f("bookings.txt");
    f >> bookingCount;
    if (!f || bookingCount < 0 || bookingCount > MAX_BOOKINGS) return false;
    for (int i = 0; i < bookingCount; i++) {
        // n is checked before it is used, because a wrong number would write outside the seats array
        int status, n;
        f >> bookings[i].id >> bookings[i].showId >> status >> bookings[i].totalPrice >> n;
        if (!f || n < 1 || n > MAX_SEATS_PER_BOOKING) return false;
        bookings[i].numSeats = n;
        if (status == ACTIVE) bookings[i].status = ACTIVE;
        else bookings[i].status = CANCELLED;
        f.ignore();                                                // skip the end of the line
        f.getline(bookings[i].customerName, NAME_SIZE);
        for (int j = 0; j < n; j++) {
            int r, c;
            f >> r >> c;
            // a seat outside the hall means the file is damaged
            if (!f || r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
            bookings[i].seats[j].row = r;
            bookings[i].seats[j].col = c;
        }
    }
    return true;
}

// ===================== M1: all the files =====================

// Checks that every show has its movie and every booking has its show
// Parameters: none
// Returns: true if the loaded data fits together
bool dataFits() {
    // -1 means the movie or the show with this id does not exist
    for (int i = 0; i < showCount; i++) if (findMovieById(shows[i].movieId) == -1) return false;
    for (int i = 0; i < bookingCount; i++) if (findShowIndexById(bookings[i].showId) == -1) return false;
    return true;
}

// Saves all the arrays. It is called after every change
// Parameters: none
// Returns: nothing
void saveAll() {
    // all the files are written again each time. It is simple, and our arrays are small
    saveMoviesAndShows();
    saveUsers();
    saveBookings();
}

// Loads all the arrays when the program starts
// Parameters: none
// Returns: false if any file is missing or damaged, so preloadData() uses the sample data
bool loadAll() {
    // && stops at the first false, so all the files must be correct
    if (loadMoviesAndShows() && loadUsers() && loadBookings() && dataFits()) {
        cout << "Saved data loaded." << endl;
        return true;
    }
    movieCount = showCount = userCount = bookingCount = 0;         // forget what was half loaded
    return false;
}
