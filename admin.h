// admin.h - admin features: movies and shows (owner: M3)
#ifndef ADMIN_H
#define ADMIN_H

// Asks for movie details and adds a new movie to movies[].
// Returns: nothing.
void addMovie();

// Asks for show details (movie, hall, time) and adds a new show to shows[].
// Returns: nothing.
void addShow();

// Searches movies[] for a movie with this id.
// Parameters: id - the movie id.
// Returns: the index in movies[], or -1 if not found.
int findMovieById(int id);

// Checks if another show already uses this hall at this time.
// Parameters: hall, hour, minute of the new show.
// Returns: true if there is a clash.
bool hallTimeClash(int hall, int hour, int minute);

#endif // ADMIN_H
