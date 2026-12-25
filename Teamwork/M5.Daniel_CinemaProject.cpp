#include <iostream>
#include <cstring>
using namespace std;

const int maxMovies = 20;
const int maxShows = 40;
const int rows = 5;     // rows 1..5
const int cols = 8;     // seats 1..8
const int nameSize = 50;

const char freeSeat = 'O';
const char bookedSeat = 'X';

struct Movie
{
    int id;
    string title;
    string genre;
    int duration;       // minutes
    double ticketPrice;
};

struct Show
{
    int id;
    int movieId;
    int hall;
    int hour;           // 0-23
    int minute;         // 0-59
    char seats[rows][cols];
};

Movie movies[maxMovies];
int movieCount = 0;
Show shows[maxShows];
int showCount = 0;

// Reads a whole number from min to max, rejecting any letters.
int readInt(int min, int max)
{
    while (true)
    {
        char text[10];
        cout.flush();
        cin.getline(text, 10);

        int value = 0;
        bool valid = text[0] != '\0';
        for (int i = 0; text[i] != '\0'; i++)
        {
            if (text[i] < '0' || text[i] > '9')
                valid = false;
            else
                value = value * 10 + (text[i] - '0');
        }

        if (valid && value >= min && value <= max)
            return value;
        cout << "Enter a number from " << min << " to " << max << ": ";
    }
}

// Reads one line of text into a C-string.
void readString(const char prompt[], char text[], int size)
{
    cout << prompt;
    cin.getline(text, size);
}

// Adds one sample show with every seat free.
void addSampleShow(int movieId, int hall, int hour, int minute)
{
    Show s;
    s.id = showCount + 1;
    s.movieId = movieId;
    s.hall = hall;
    s.hour = hour;
    s.minute = minute;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            s.seats[r][c] = freeSeat;
    shows[showCount] = s;
    showCount++;
}

// Fills the movies and shows arrays with sample data.
void preloadData()
{
    movies[0] = {1, "Inception", "Sci-Fi", 148, 80.0};
    movies[1] = {2, "The Lion King", "Animation", 88, 60.0};
    movies[2] = {3, "The Dark Knight", "Action", 152, 100.0};
    movieCount = 3;

    addSampleShow(1, 1, 14, 0);   // Inception, hall 1, 14:00
    addSampleShow(1, 2, 20, 0);   // Inception, hall 2, 20:00
    addSampleShow(2, 1, 17, 0);   // Lion King, hall 1, 17:00
    addSampleShow(3, 3, 21, 0);   // Dark Knight, hall 3, 21:00

    shows[0].seats[0][0] = bookedSeat;   // one booked seat, so counts aren't all 40/40
}

// Lowercases a C-string in place.
void toLower(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] = str[i] - 'A' + 'a';
    }
}

// Counts the free seats in one show.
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
void printMovieWithShows(int movieIndex)
{
    cout << "[" << movies[movieIndex].id << "] " << movies[movieIndex].title
         << " (" << movies[movieIndex].genre << ", "
         << movies[movieIndex].duration << " min, $"
         << movies[movieIndex].ticketPrice << ")\n";

    bool hasShow = false;
    for (int j = 0; j < showCount; j++)
    {
        if (shows[j].movieId == movies[movieIndex].id)
        {
            hasShow = true;
            cout << "    Show " << shows[j].id << " | Hall " << shows[j].hall << " | ";
            if (shows[j].hour < 10) cout << "0";
            cout << shows[j].hour << ":";
            if (shows[j].minute < 10) cout << "0";
            cout << shows[j].minute;
            cout << " | " << countFreeSeats(shows[j]) << "/" << (rows * cols) << " free\n";
        }
    }
    if (!hasShow)
        cout << "    (no shows yet)\n";
}

// Prints every movie with its shows.
void viewMoviesAndShows()
{
    cout << "\n===== MOVIES & SHOWS =====\n";
    for (int i = 0; i < movieCount; i++)
        printMovieWithShows(i);
}

// Searches movies by title or genre, case-insensitive.
void searchMovie()
{
    char keyword[nameSize];
    readString("Search (title or genre): ", keyword, nameSize);
    toLower(keyword);

    cout << "\n===== SEARCH RESULTS =====\n";
    bool found = false;
    for (int i = 0; i < movieCount; i++)
    {
        char title[nameSize];
        char genre[nameSize];
        strcpy(title, movies[i].title.c_str());
        strcpy(genre, movies[i].genre.c_str());
        toLower(title);
        toLower(genre);

        if (strstr(title, keyword) != NULL || strstr(genre, keyword) != NULL)
        {
            found = true;
            printMovieWithShows(i);
        }
    }

    if (!found)
        cout << "No movies matched \"" << keyword << "\".\n";
}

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
        case 3: cout << "[M4 booking flow goes here]\n"; break;
        case 4: cout << "[M6 cancel flow goes here]\n"; break;
        }
    } while (choice != 0);
}

// Demo entry point: skips login, goes straight to the customer session.
int main()
{
    preloadData();
    runCustomerSession("Daniel");
    cout << "Goodbye!\n";
    return 0;
}
