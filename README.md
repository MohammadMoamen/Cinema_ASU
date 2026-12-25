# ASU CINEMA SYSTEM

Console cinema ticket booking system in C++17 — CSE141 team project.

## Team roles

| Member | Role | Files owned | main.cpp block |
|---|---|---|---|
| M1 | Core data and integration lead | `data.h/.cpp`, `utils.h/.cpp`, users, bookings and `loadAll`/`saveAll` in `fileio.cpp`, README, build files | `runStartMenu`, `main` |
| M2 | Login and sign-up | `auth.h/.cpp` | `runAdminLogin`, `runCustomerEntry` |
| M3 | Admin: movies and shows | `admin.h/.cpp`, `saveMoviesAndShows`/`loadMoviesAndShows` in `fileio.cpp` | `runAdminSession` |
| M4 | Seat map and booking | `booking.h/.cpp` | `runBookingFlow` |
| M5 | Customer browsing | `customer.h/.cpp` | `runCustomerSession` |
| M6 | Cancellation and reports | `reports.h/.cpp` | `runCancelFlow`, `runReportsMenu` |

**Status:** all six parts are joined. The original parts are in `Teamwork/`, and the changes made
while joining are listed at the top of each file and marked with `CHANGED`.

## Team rules

1. **Edit only your own block of `main.cpp`.** Each block starts with a banner like
   `// ===================== M3: admin session (owner: M3) =====================`.
2. **Struct or prototype changes need a team vote.** This means `data.h`, every `.h` file,
   and the frozen prototypes at the top of `main.cpp`.
3. Course rules: arrays, structs and functions only. No classes, no `std::vector`,
   no `std::string` inside structs (use `char` arrays). No pointers except array parameters.
4. Put a comment above every function (what it does, its parameters, what it returns).
   Every header has include guards.
5. Read user input only with the helpers in `utils.h`
   (`readInt`, `readDouble`, `readString`, `readYesNo`). They reject bad input, and
   `readString` works straight after `readInt`.
6. File I/O (bonus) goes in `fileio.cpp` only, **never in `main.cpp`**.
7. Work on your own branch (`m2-auth`, `m3-admin`, `m4-booking`, `m5-customer`,
   `m6-reports`). Merge into `main` only after it compiles with no warnings.

## Building

### Visual Studio
1. Create a new **Console App** (C++) project.
2. Delete the `.cpp` file Visual Studio creates for you.
3. Add every `.cpp` and `.h` file from this folder (not from `Teamwork/`) to the project
   (*Project → Add Existing Item…*).
4. Set *Project → Properties → C/C++ → Language → C++ Language Standard* to **ISO C++17**.
5. Build and run (Ctrl+F5).

Every `.cpp` that uses `strcpy` starts with `#define _CRT_SECURE_NO_WARNINGS`.
Put that line at the top of your file too if you use `strcpy`, `strcat` and similar,
or Visual Studio will refuse to compile it.

### g++ (MinGW / MSYS2 / Linux)
```
g++ -std=c++17 -Wall *.cpp -o cinema
```
On Windows you can also double-click or run `build.bat`.

## Window version (GUI)

The window version is in the `gui/` folder. It uses the same data and checks as the console
version. The console version does not need anything from this folder.

1. Install raylib once, in the MSYS2 terminal: `pacman -S mingw-w64-ucrt-x86_64-raylib`
2. Run `gui\build_gui.bat`
3. Open `gui_app\cinema_gui.exe`. To send it to someone, zip the whole `gui_app` folder.

| File | What is in it |
|---|---|
| `gui.h` | Colors, the `App` struct and all the prototypes |
| `gui_main.cpp` | Opens the window and draws the current screen |
| `widgets.cpp` | Buttons, text boxes, text and lists |
| `images.cpp`, `images/` | The posters and logos. `1.png` is the poster of movie 1, and so on |
| `rules.cpp` | Booking, sign up, add movie and add show, without `cin` and `cout` |
| `screens_login.cpp`, `screens_customer.cpp`, `screens_admin.cpp` | The screens |

It saves its four files beside `cinema_gui.exe`, separate from the console version's files.

**Library used:** [raylib](https://www.raylib.com) 6.0 by Ramon Santamaria and contributors (zlib/libpng license),
which uses [GLFW](https://www.glfw.org). It only draws the window and reads the mouse and keyboard.

**Images:** the movie posters and the Absolute ASU opening picture were made with Google Gemini. The faculty logo belongs to the
Faculty of Engineering, Ain Shams University.

## Default logins

| Role | Name | Password |
|---|---|---|
| Admin | `admin` | `admin123` |
| Customer | `ali` | `1234` |

## Saved data

The program saves after every change to `movies.txt`, `shows.txt`, `users.txt` and `bookings.txt`
in the folder it runs from, and loads them when it starts. Delete the four files to go back to the
sample data. Passwords are saved as plain text, because this is a course project.

## Sample data

Loaded by `preloadData()` in `data.cpp` (only if `loadAll()` doesn't load saved files):

- 7 movies, all engineering, college and programming memes
- 7 shows in halls 1–4. The seat map is 5 rows × 8 seats, with `O` for free and `X` for booked.
- No bookings
