// gui.h - everything the window version shares between its files
// The window is drawn with raylib (https://www.raylib.com), a free C library.
// The data and the checks come from the console version (data.h, auth.h, admin.h ...).
#ifndef GUI_H
#define GUI_H

#include "raylib.h"
#include "../data.h"

// Places and sizes are in pixels. x grows to the right, y grows down, and 0, 0 is the top left corner
const int WIDTH = 1000, HEIGHT = 700;                    // window size
const int SMALL = 18, NORMAL = 22, BIG = 40;             // text sizes
const int MAX_BOXES = 4;                                 // most text boxes on one screen
const int MESSAGE_SIZE = 100;

// The colors mix the faculty logo (blue) with our first cinema look (dark, gold and teal)
// Each color is red, green, blue and how solid it is, all from 0 to 255
const Color BACK = { 18, 19, 32, 255 };                  // window background
const Color PANEL = { 31, 36, 58, 255 };                 // cards and the top bar
const Color LINES = { 82, 94, 128, 255 };                // borders
const Color FACULTY = { 6, 96, 159, 255 };               // the blue of the faculty logo, for normal buttons
const Color TEXT = { 245, 238, 226, 255 };
const Color SOFT = { 176, 184, 206, 255 };               // less important text
const Color ACCENT = { 245, 190, 65, 255 };              // main buttons and picked seats
const Color SEAT = { 72, 150, 140, 255 };                // free seats
const Color GOOD = { 130, 210, 140, 255 };
const Color BAD = { 255, 130, 120, 255 };

// The name of every screen. app.screen saves which one is open now
enum Screen {
    OPENING_SCREEN, START_SCREEN, ADMIN_LOGIN_SCREEN, CUSTOMER_LOGIN_SCREEN,
    MOVIES_SCREEN, SEATS_SCREEN, TICKET_SCREEN, MY_BOOKINGS_SCREEN,
    ADMIN_SCREEN, ADD_MOVIE_SCREEN, ADD_SHOW_SCREEN, REPORTS_SCREEN
};

// Everything the window needs to remember between frames
struct App {
    Screen screen;
    bool quit;
    int userIndex;                       // who is logged in (place in users array)
    int tries;                           // wrong admin log ins
    int showIndex;                       // the show opened in the seats screen
    int bookingIndex;                    // the booking printed on the ticket
    int cancelId;                        // the booking waiting for a second click to cancel, 0 for none
    bool showMoney;                      // reports screen: true for revenue, false for occupancy
    int movieId, hall;                   // chosen in the add show screen
    bool picked[ROWS][COLS];             // seats the customer clicked
    char boxes[MAX_BOXES][NAME_SIZE];    // what is typed in the text boxes
    int boxCount;                        // text boxes on this screen
    int focus;                           // the text box we are typing in, -1 for none
    float scroll;                        // how far the list is scrolled
    Rectangle clickArea;                 // buttons work only inside this area
    char message[MESSAGE_SIZE];
    bool goodMessage;
    Font small, normal, big;
    Texture2D posters[MAX_MOVIES];       // the poster of movie id 1 is in place 0
    Texture2D faculty, logo;             // the faculty logo and the cinema logo
    Texture2D opening;                   // the Absolute ASU picture
    float time;                          // seconds since the opening screen started
};

// images.cpp - posters and logos
// A Texture2D is an image that is ready to be drawn. App& means the real app is changed, not a copy
Texture2D loadImage(const char name[]);
void loadImages(App& app);
void drawPoster(const App& app, int movieId, int x, int y, int w);
void drawFaculty(const App& app, int x, int y, int size);

// widgets.cpp - buttons, text boxes and text
void loadFonts(App& app);
void goTo(App& app, Screen screen);
void setMessage(App& app, const char text[], bool good);
Font pickFont(const App& app, int size);
int textWidth(const App& app, const char text[], int size);
void label(const App& app, const char text[], int x, int y, int size, Color color);
void labelFit(const App& app, const char text[], int x, int y, int size, Color color, int maxWidth);
void labelCenter(const App& app, const char text[], int x, int y, int size, Color color);
bool button(const App& app, int x, int y, int w, int h, const char text[], Color color);
void textBox(App& app, int id, int x, int y, int w, const char title[], int size, bool hidden);
void drawMessage(const App& app, int x, int y);
void topBar(const App& app, const char title[], const char subtitle[]);
void startList(App& app, int y, int h, int contentHeight);
void endList(App& app);

// rules.cpp - the same rules as the console version, without cin and cout
bool textToNumber(const char text[], double& x);
bool textToInt(const char text[], int min, int max, int& x);
bool isBlank(const char text[]);
bool signUp(const char name[], const char password[], char message[]);
bool saveMovie(const char title[], const char genre[], const char duration[], const char price[], char message[]);
bool saveShow(int movieId, int hall, const char hour[], const char minute[], char message[]);
int countPicked(const bool picked[ROWS][COLS]);
double findDiscount(double price, int count);
int saveBooking(int showIndex, const char customerName[], const bool picked[ROWS][COLS], char message[]);
bool movieMatches(int movieIndex, const char word[]);
int countShows(int movieId);
double movieRevenue(int movieId);
int movieTickets(int movieId);

// screens
// Each function draws one full screen, and also reacts to the clicks on it
void drawOpening(App& app);              // screens_login.cpp
void drawStart(App& app);
void drawAdminLogin(App& app);
void drawCustomerLogin(App& app);
void drawMovies(App& app);               // screens_customer.cpp
void drawSeats(App& app);
void drawTicket(App& app);
void drawMyBookings(App& app);
void drawMovieList(App& app, const char word[], int y, int h);
void drawAdmin(App& app);                // screens_admin.cpp
void drawAddMovie(App& app);
void drawAddShow(App& app);
void drawOccupancy(App& app);
void drawRevenue(App& app);
void drawReports(App& app);

#endif
