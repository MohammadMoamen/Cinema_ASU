// admin.cpp - admin features: movies and shows (owner: M3)
#include <iostream>
#include "admin.h"
#include "data.h"
#include "utils.h"
using namespace std;

// Asks for movie details and adds a new movie to movies[].
// Returns: nothing.
void addMovie() {
    cout << "TODO: addMovie (M3)\n";
}

// Asks for show details (movie, hall, time) and adds a new show to shows[].
// Returns: nothing.
void addShow() {
    cout << "TODO: addShow (M3)\n";
}

// Searches movies[] for a movie with this id.
// Parameters: id - the movie id.
// Returns: the index in movies[], or -1 if not found.
int findMovieById(int id) {
    cout << "TODO: findMovieById (M3)\n";
    (void)id;   // unused until implemented
    return -1;
}

// Checks if another show already uses this hall at this time.
// Parameters: hall, hour, minute of the new show.
// Returns: true if there is a clash.
bool hallTimeClash(int hall, int hour, int minute) {
    cout << "TODO: hallTimeClash (M3)\n";
    (void)hall; (void)hour; (void)minute;   // unused until implemented
    return false;
}
