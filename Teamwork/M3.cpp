// =====================================================
//  M3_simple.cpp  -  M3 part, written with basic C++ only
//  Build:  g++ M3_simple.cpp -o m3
//  Run:    ./m3
//
//  Time is stored as two numbers: hour and minute
//  (no text parsing needed).
// =====================================================
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ================= data (shared with M1) =================
const int MAX_MOVIES = 20;
const int MAX_SHOWS  = 40;
const int ROWS = 5;   // rows A..E
const int COLS = 8;   // seats 1..8

struct Movie {
    int id;
    string title;
    string genre;
    int duration;      // minutes
};

struct Show {
    int id;
    int movieId;
    int hall;
    int hour;          // 0..23
    int minute;        // 0..59
    double price;
    char seats[ROWS][COLS];   // '0' free, 'X' booked
};

Movie movies[MAX_MOVIES];
int movieCount = 0;
Show shows[MAX_SHOWS];
int showCount = 0;

// ================= simple input helpers =================
// Reads a whole number between minVal and maxVal.
int readInt(string prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << prompt;
        cin >> x;
        if (cin.fail()) {            // user typed letters
            cin.clear();             // reset cin
            cin.ignore(1000, '\n');  // throw away the bad line
            cout << "Please enter a number.\n";
        } else if (x < minVal || x > maxVal) {
            cout << "Enter a number from " << minVal << " to " << maxVal << ".\n";
        } else {
            cin.ignore(1000, '\n');  // remove the Enter key
            return x;
        }
    }
}

double readPrice(string prompt) {
    double x;
    while (true) {
        cout << prompt;
        cin >> x;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number.\n";
        } else if (x <= 0) {
            cout << "Price must be more than 0.\n";
        } else {
            cin.ignore(1000, '\n');
            return x;
        }
    }
}

// Reads a full line (so titles like "The Lion King" work).
string readText(string prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (s != "") return s;
        cout << "Cannot be empty.\n";
    }
}

// Prints a time like 9:5 as 09:05
void printTime(int hour, int minute) {
    if (hour < 10) cout << "0";
    cout << hour << ":";
    if (minute < 10) cout << "0";
    cout << minute;
}

// ================= sample data =================
void addSampleShow(int movieId, int hall, int hour, int minute, double price) {
    Show s;
    s.id = showCount + 1;
    s.movieId = movieId;
    s.hall = hall;
    s.hour = hour;
    s.minute = minute;
    s.price = price;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            s.seats[r][c] = '0';
    shows[showCount] = s;
    showCount++;
}

void preloadData() {
    movies[0] = {1, "Inception", "Sci-Fi", 148};
    movies[1] = {2, "The Lion King", "Animation", 88};
    movies[2] = {3, "The Dark Knight", "Action", 152};
    movieCount = 3;

    addSampleShow(1, 1, 14, 0, 80);    // Inception, hall 1, 14:00
    addSampleShow(1, 2, 20, 0, 100);   // Inception, hall 2, 20:00
    addSampleShow(2, 1, 17, 0, 60);    // Lion King, hall 1, 17:00
    addSampleShow(3, 3, 21, 0, 100);   // Dark Knight, hall 3, 21:00
}

// ================= M3 FUNCTIONS =================

// Returns the position of the movie in the array, or -1 if not found.
int findMovieById(int id) {
    for (int i = 0; i < movieCount; i++) {
        if (movies[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Returns true if the hall is already busy during the new show.
bool hallTimeClash(int hall, int hour, int minute, int duration) {
    int newStart = hour * 60 + minute;      // e.g. 15:30 -> 930
    int newEnd   = newStart + duration;

    for (int i = 0; i < showCount; i++) {
        if (shows[i].hall == hall) {
            int movieIndex = findMovieById(shows[i].movieId);
            int oldStart = shows[i].hour * 60 + shows[i].minute;
            int oldEnd   = oldStart + movies[movieIndex].duration;

            // Two shows clash if each one starts before the other ends
            if (newStart < oldEnd && oldStart < newEnd) {
                cout << "Clash with show " << shows[i].id << " ("
                     << movies[movieIndex].title << " at ";
                printTime(shows[i].hour, shows[i].minute);
                cout << ").\n";
                return true;
            }
        }
    }
    return false;
}

void addMovie() {
    if (movieCount == MAX_MOVIES) {
        cout << "Movie list is full.\n";
        return;
    }
    Movie m;
    m.id = movieCount + 1;
    m.title = readText("Title: ");
    m.genre = readText("Genre: ");
    m.duration = readInt("Duration (minutes): ", 1, 300);

    movies[movieCount] = m;
    movieCount++;
    cout << "Movie added with ID " << m.id << ".\n";
}

void addShow() {
    if (showCount == MAX_SHOWS) {
        cout << "Show list is full.\n";
        return;
    }

    // 1) show the movies
    cout << "\nMovies:\n";
    for (int i = 0; i < movieCount; i++) {
        cout << "  [" << movies[i].id << "] " << movies[i].title
             << " (" << movies[i].duration << " min)\n";
    }

    // 2) pick a movie that exists
    int movieId = readInt("Movie ID: ", 1, 1000);
    int movieIndex = findMovieById(movieId);
    if (movieIndex == -1) {
        cout << "No movie with that ID.\n";
        return;
    }

    // 3) hall and time
    int hall   = readInt("Hall (1-10): ", 1, 10);
    int hour   = readInt("Hour (0-23): ", 0, 23);
    int minute = readInt("Minute (0-59): ", 0, 59);

    // 4) no clash
    if (hallTimeClash(hall, hour, minute, movies[movieIndex].duration)) {
        cout << "Hall is busy at that time. Show not added.\n";
        return;
    }

    // 5) price
    double price = readPrice("Ticket price: ");

    // 6) create the show, every seat '0'
    Show s;
    s.id = showCount + 1;
    s.movieId = movieId;
    s.hall = hall;
    s.hour = hour;
    s.minute = minute;
    s.price = price;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            s.seats[r][c] = '0';
        }
    }
    shows[showCount] = s;
    showCount++;
    cout << "Show added with ID " << s.id << ".\n";
}

// ================= test helpers =================
void viewMoviesAndShows() {
    cout << "\n===== MOVIES & SHOWS =====\n";
    for (int i = 0; i < movieCount; i++) {
        cout << "[" << movies[i].id << "] " << movies[i].title
             << " (" << movies[i].genre << ", " << movies[i].duration << " min)\n";
        for (int j = 0; j < showCount; j++) {
            if (shows[j].movieId == movies[i].id) {
                cout << "    Show " << shows[j].id << " | Hall " << shows[j].hall << " | ";
                printTime(shows[j].hour, shows[j].minute);
                cout << " | " << shows[j].price << "\n";
            }
        }
    }
}

void printSeatMap() {
    int id = readInt("Show ID: ", 1, 1000);
    for (int i = 0; i < showCount; i++) {
        if (shows[i].id == id) {
            cout << "\n    1 2 3 4 5 6 7 8\n";
            for (int r = 0; r < ROWS; r++) {
                cout << "  " << char('A' + r) << " ";
                for (int c = 0; c < COLS; c++) {
                    cout << shows[i].seats[r][c] << " ";
                }
                cout << "\n";
            }
            return;
        }
    }
    cout << "No show with that ID.\n";
}

// ================= BONUS: save / load files =================
// Each value is written on its own line, so reading back is easy.
void saveMoviesAndShows() {
    ofstream mf("movies.txt");
    mf << movieCount << "\n";
    for (int i = 0; i < movieCount; i++) {
        mf << movies[i].id << "\n"
           << movies[i].title << "\n"
           << movies[i].genre << "\n"
           << movies[i].duration << "\n";
    }
    mf.close();

    ofstream sf("shows.txt");
    sf << showCount << "\n";
    for (int i = 0; i < showCount; i++) {
        sf << shows[i].id << " " << shows[i].movieId << " " << shows[i].hall << " "
           << shows[i].hour << " " << shows[i].minute << " " << shows[i].price << "\n";
        for (int r = 0; r < ROWS; r++) {          // seat map: one row per line
            for (int c = 0; c < COLS; c++) {
                sf << shows[i].seats[r][c];
            }
            sf << "\n";
        }
    }
    sf.close();
    cout << "Saved " << movieCount << " movies and " << showCount << " shows.\n";
}

bool loadMoviesAndShows() {
    ifstream mf("movies.txt");
    ifstream sf("shows.txt");
    if (!mf || !sf) return false;      // files don't exist yet

    mf >> movieCount;
    for (int i = 0; i < movieCount; i++) {
        mf >> movies[i].id;
        mf.ignore();                    // skip the end of the line
        getline(mf, movies[i].title);
        getline(mf, movies[i].genre);
        mf >> movies[i].duration;
    }

    sf >> showCount;
    for (int i = 0; i < showCount; i++) {
        sf >> shows[i].id >> shows[i].movieId >> shows[i].hall
           >> shows[i].hour >> shows[i].minute >> shows[i].price;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                sf >> shows[i].seats[r][c];
            }
        }
    }
    cout << "Loaded " << movieCount << " movies and " << showCount << " shows.\n";
    return true;
}

// ================= runAdminSession (M3 part of main.cpp) =================
void runAdminSession() {
    while (true) {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add movie\n";
        cout << "2. Add show\n";
        cout << "3. View movies and shows (test)\n";
        cout << "4. View seat map (test)\n";
        cout << "5. Save to files (bonus)\n";
        cout << "0. Log out\n";
        int choice = readInt("Choose: ", 0, 5);

        if (choice == 1) addMovie();
        else if (choice == 2) addShow();
        else if (choice == 3) viewMoviesAndShows();
        else if (choice == 4) printSeatMap();
        else if (choice == 5) saveMoviesAndShows();
        else {
            cout << "Logged out.\n";
            return;
        }
    }
}

int main() {
    if (!loadMoviesAndShows()) {
        preloadData();
    }
    runAdminSession();
    return 0;
}
