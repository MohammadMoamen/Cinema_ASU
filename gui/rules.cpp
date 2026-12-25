// rules.cpp - the same rules as the console version, without cin and cout
// The console functions ask and print while they work, so the window cannot call them.
// These follow the same checks, and use the team's functions that do not read input.
#define _CRT_SECURE_NO_WARNINGS          // Visual Studio refuses strcpy without this
#include <cstring>
#include "gui.h"
#include "../admin.h"
#include "../auth.h"
#include "../booking.h"
#include "../customer.h"
#include "../fileio.h"
using namespace std;

// Changes a text to a number, like "85.5" to 85.5
// Parameters: text - the text, x - gets the number
// Returns: false if the text is not a positive number
bool textToNumber(const char text[], double& x) {
    double place = 0;                                    // 0 before the dot, then 0.1, 0.01 ...
    int digits = 0;
    x = 0;
    // read the letters one by one. '5' - '0' gives the number 5
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '.' && place == 0) place = 0.1;
        else if (text[i] >= '0' && text[i] <= '9') {
            digits++;
            // before the dot: 8 then 5 gives 8 * 10 + 5 = 85. After it: add 0.1, 0.01 ... of the digit
            if (place == 0) x = x * 10 + (text[i] - '0');
            else { x += (text[i] - '0') * place; place /= 10; }
        }
        else return false;
    }
    return digits > 0;
}

// Changes a text to a whole number and checks its range
// Parameters: text - the text, min, max - the allowed range, x - gets the number
// Returns: true if it is a correct number
bool textToInt(const char text[], int min, int max, int& x) {
    double d;
    // strchr looks for a letter in a text. A whole number has no dot
    if (strchr(text, '.') != NULL || !textToNumber(text, d)) return false;
    if (d < min || d > max) return false;
    x = (int)d;
    return true;
}

// Checks if a text is empty or starts with a space
// Parameters: text - the text
// Returns: true if it is not a good name
bool isBlank(const char text[]) {
    return text[0] == '\0' || text[0] == ' ';
}

// Creates a customer account (same checks as M2's customerSignUp)
// Parameters: name, password - what was typed, message - gets the result
// Returns: true if the account was created
bool signUp(const char name[], const char password[], char message[]) {
    // each line checks one thing, writes the problem in message, and stops
    if (userCount >= MAX_USERS) { strcpy(message, "Sorry, no more accounts can be created."); return false; }
    if (isBlank(name)) { strcpy(message, "The name cannot be empty or start with a space."); return false; }
    if (findUserByName(name) != -1) { strcpy(message, "This name is already taken."); return false; }
    if (password[0] == '\0') { strcpy(message, "The password cannot be empty."); return false; }
    // everything is correct: add the user and save the files
    addSampleUser(name, password, CUSTOMER);
    saveAll();
    strcpy(message, "Account created. You can log in now.");
    return true;
}

// Adds a movie (same checks as M3's addMovie)
// Parameters: title, genre, duration, price - what was typed, message - gets the result
// Returns: true if the movie was added
bool saveMovie(const char title[], const char genre[], const char duration[], const char price[], char message[]) {
    int minutes;
    double money;
    // the text boxes give text, so textToInt and textToNumber change it to numbers
    if (movieCount >= MAX_MOVIES) { strcpy(message, "The movie list is full."); return false; }
    if (isBlank(title)) { strcpy(message, "The title cannot be empty or start with a space."); return false; }
    if (isBlank(genre)) { strcpy(message, "The genre cannot be empty or start with a space."); return false; }
    if (!textToInt(duration, 1, 300, minutes)) { strcpy(message, "The duration must be from 1 to 300 minutes."); return false; }
    if (!textToNumber(price, money) || money <= 0) { strcpy(message, "The price must be a number more than 0."); return false; }
    addSampleMovie(title, genre, minutes, money);
    saveAll();
    strcpy(message, "Movie added.");
    return true;
}

// Adds a show (same checks as M3's addShow)
// Parameters: movieId, hall - what was chosen, hour, minute - what was typed, message - gets the result
// Returns: true if the show was added
bool saveShow(int movieId, int hall, const char hour[], const char minute[], char message[]) {
    int h, m, movieIndex = findMovieById(movieId);
    // the last check uses M3's hallTimeClash()
    if (showCount >= MAX_SHOWS) { strcpy(message, "The show list is full."); return false; }
    if (movieIndex == -1) { strcpy(message, "Choose a movie first."); return false; }
    if (hall < 1 || hall > 5) { strcpy(message, "Choose a hall first."); return false; }
    if (!textToInt(hour, 0, 23, h)) { strcpy(message, "The hour must be from 0 to 23."); return false; }
    if (!textToInt(minute, 0, 59, m)) { strcpy(message, "The minute must be from 0 to 59."); return false; }
    if (hallTimeClash(hall, h, m, movies[movieIndex].duration)) { strcpy(message, "This hall is busy at that time."); return false; }
    addSampleShow(movieId, hall, h, m);
    saveAll();
    strcpy(message, "Show added.");
    return true;
}

// Counts the seats the customer clicked
// Parameters: picked - true for each clicked seat
// Returns: how many
int countPicked(const bool picked[ROWS][COLS]) {
    int count = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) if (picked[r][c]) count++;
    }
    return count;
}

// Finds the discount (same as M4: 10% for 4 tickets or more)
// Parameters: price - the price of one ticket, count - how many tickets
// Returns: the money taken off
double findDiscount(double price, int count) {
    if (count >= 4) return price * count * 0.10;
    return 0;
}

// Books the clicked seats (same steps as M4's bookSeats: check every seat, then mark them)
// Parameters: showIndex - the show, customerName - who is booking, picked - the clicked seats,
//             message - gets the problem if there is one
// Returns: the place of the new booking in the bookings array, or -1 if nothing was booked
int saveBooking(int showIndex, const char customerName[], const bool picked[ROWS][COLS], char message[]) {
    int count = countPicked(picked);
    int movieIndex = findMovieById(shows[showIndex].movieId);
    if (bookingCount >= MAX_BOOKINGS) { strcpy(message, "The booking list is full."); return -1; }
    if (count == 0) { strcpy(message, "Click the seats you want first."); return -1; }
    if (movieIndex == -1) { strcpy(message, "The movie of this show was not found."); return -1; }
    for (int r = 0; r < ROWS; r++) {                     // check every seat before marking any seat
        for (int c = 0; c < COLS; c++) {
            if (picked[r][c] && shows[showIndex].seats[r][c] != FREE_SEAT) {
                strcpy(message, "One of these seats is already booked.");
                return -1;
            }
        }
    }

    // now fill the booking in the first empty place
    int b = bookingCount, n = 0;                         // first empty place, and seats saved so far
    double price = movies[movieIndex].ticketPrice;
    bookings[b].id = nextBookingId();
    strcpy(bookings[b].customerName, customerName);
    bookings[b].showId = shows[showIndex].id;
    bookings[b].numSeats = count;
    bookings[b].totalPrice = price * count - findDiscount(price, count);
    bookings[b].status = ACTIVE;
    // mark each picked seat as booked, and save its place in the booking
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (!picked[r][c]) continue;
            shows[showIndex].seats[r][c] = BOOKED_SEAT;
            bookings[b].seats[n].row = r;
            bookings[b].seats[n].col = c;
            n++;
        }
    }
    bookingCount++;
    saveAll();
    return b;
}

// Checks if a movie has the word in its title or genre (same as M5's searchMovie)
// Parameters: movieIndex - the movie, word - what was typed
// Returns: true if it matches
bool movieMatches(int movieIndex, const char word[]) {
    // work on copies in small letters, so "DRAMA" finds "Drama". An empty word matches every movie
    char w[NAME_SIZE], title[NAME_SIZE], genre[NAME_SIZE];
    strcpy(w, word);
    strcpy(title, movies[movieIndex].title);
    strcpy(genre, movies[movieIndex].genre);
    toLower(w);
    toLower(title);
    toLower(genre);
    return strstr(title, w) != NULL || strstr(genre, w) != NULL;
}

// Counts the shows of one movie
// Parameters: movieId - the movie
// Returns: how many shows
int countShows(int movieId) {
    int count = 0;
    for (int i = 0; i < showCount; i++) if (shows[i].movieId == movieId) count++;
    return count;
}

// Adds the money of the active bookings of one movie (same as M6's revenueReport)
// Parameters: movieId - the movie
// Returns: the money in EGP
double movieRevenue(int movieId) {
    double sum = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].status != ACTIVE) continue;
        // booking -> show -> movie: a booking does not save its movie, so we ask the show
        if (shows[findShowIndexById(bookings[i].showId)].movieId == movieId) sum += bookings[i].totalPrice;
    }
    return sum;
}

// Counts the tickets of the active bookings of one movie
// Parameters: movieId - the movie
// Returns: how many tickets
int movieTickets(int movieId) {
    int sum = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].status != ACTIVE) continue;
        // the same way, but it adds the tickets
        if (shows[findShowIndexById(bookings[i].showId)].movieId == movieId) sum += bookings[i].numSeats;
    }
    return sum;
}
