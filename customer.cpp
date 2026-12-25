// customer.cpp - browse and search the movies (owner: M5)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - removed main(), the structs, the sample data, readInt() and readString(): they are shared now
//   - removed .c_str() in searchMovie(): title and genre are char arrays now
//   - M5's constant names below now take their values from data.h: so M5's code stays the same
//   - the price is printed in EGP, not $: the same as M4's tickets
//   - moved runCustomerSession() to main.cpp: all the flows are there
#define _CRT_SECURE_NO_WARNINGS          // CHANGED: Visual Studio refuses strcpy without this
#include <iostream>
#include <cstring>
#include "customer.h"
#include "data.h"
#include "utils.h"
using namespace std;

const int rows = ROWS;                   // CHANGED: values come from data.h
const int cols = COLS;
const int nameSize = NAME_SIZE;
const char freeSeat = FREE_SEAT;

// Lowercases a C-string in place.
// Parameters: str - the text, it is changed itself (arrays are not copied)
// Returns: nothing
void toLower(char str[])
{
    // '\0' marks the end of the text
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
            // move the letter from the capital letters to the same place in the small ones
            str[i] = str[i] - 'A' + 'a';
    }
}

// Counts the free seats in one show.
// Parameters: show - the show itself (M4's countFreeSeats takes its place in the array)
// Returns: how many seats are free
int countFreeSeats(Show show)
{
    int free = 0;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (show.seats[r][c] == freeSeat)
                free++;
    return free;
}

// Prints one movie and its shows with free-seat counts.
// Parameters: movieIndex - the place of the movie in the array
// Returns: nothing
void printMovieWithShows(int movieIndex)
{
    cout << "[" << movies[movieIndex].id << "] " << movies[movieIndex].title
         << " (" << movies[movieIndex].genre << ", "
         << movies[movieIndex].duration << " min, "
         << movies[movieIndex].ticketPrice << " EGP)\n";   // CHANGED: was $, M4 prints EGP

    // a movie can have many shows, so look at all of them and print the ones with its id
    bool hasShow = false;
    for (int j = 0; j < showCount; j++)
    {
        if (shows[j].movieId == movies[movieIndex].id)
        {
            hasShow = true;
            cout << "    Show " << shows[j].id << " | Hall " << shows[j].hall << " | ";
            // print 9:5 as 09:05
            if (shows[j].hour < 10) cout << "0";
            cout << shows[j].hour << ":";
            if (shows[j].minute < 10) cout << "0";
            cout << shows[j].minute;
            cout << " | " << countFreeSeats(shows[j]) << "/" << (rows * cols) << " free\n";
        }
    }
    // hasShow is still false if the loop found nothing
    if (!hasShow)
        cout << "    (no shows yet)\n";
}

// Prints every movie with its shows.
// Parameters: none
// Returns: nothing
void viewMoviesAndShows()
{
    cout << "\n===== MOVIES & SHOWS =====\n";
    for (int i = 0; i < movieCount; i++)
        printMovieWithShows(i);
}

// Searches movies by title or genre, case-insensitive.
// Parameters: none
// Returns: nothing
void searchMovie()
{
    char keyword[nameSize];
    readString("Search (title or genre): ", keyword, nameSize);
    // make everything small letters, so "DRAMA" finds "Drama"
    toLower(keyword);

    cout << "\n===== SEARCH RESULTS =====\n";
    bool found = false;
    for (int i = 0; i < movieCount; i++)
    {
        // work on copies, so the real title and genre do not change
        char title[nameSize];
        char genre[nameSize];
        strcpy(title, movies[i].title);    // CHANGED: removed .c_str()
        strcpy(genre, movies[i].genre);    // CHANGED: removed .c_str()
        toLower(title);
        toLower(genre);

        // strstr looks for a text inside another one, and gives NULL if it is not there
        if (strstr(title, keyword) != NULL || strstr(genre, keyword) != NULL)
        {
            found = true;
            printMovieWithShows(i);
        }
    }

    if (!found)
        cout << "No movies matched \"" << keyword << "\".\n";
}
