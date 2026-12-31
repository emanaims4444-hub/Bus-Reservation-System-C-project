# NOVA BUS LINES – Smart Bus Reservation Portal

A colorful, menu-driven bus reservation system written in C++ using OOP, STL vectors, and file handling.

## Features
- Home page with eight connected menu options
- Bus details for the Islamabad–Lahore route
- 40-seat live seat map (green = available, red = booked)
- Ticket booking with unique booking IDs and duplicate-seat prevention
- View all active bookings in a table
- Find a reservation by booking ID
- Cancel a booking and release its seat
- Travel summary with occupancy and ticket revenue
- Persistent records stored in `bookings.txt`

## Project structure

```text
NOVA_BUS_LINES/
├── main.cpp
├── README.md
├── .gitignore
└── bookings.txt
```

`bookings.txt` is created automatically when the first booking is saved. It is included as an empty starter data file.

## Requirements
- GCC compiler (g++)
- Visual Studio Code (optional)
- A terminal that supports ANSI color escape sequences

## Compile

Open a terminal in this folder and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o nova_bus
```

## Run

### Windows (PowerShell / CMD)

```powershell
.\nova_bus.exe
```

### Linux / macOS

```bash
./nova_bus
```

Keep the program running from this project folder so it reads and writes the local `bookings.txt` file.

## Data format

Each active booking is stored as one line:

```text
BookingID|PassengerName|SeatNumber|Fare
```

The application loads valid records at startup and rewrites the file after every booking or cancellation. Cancelled bookings are removed from the active records; booking IDs continue from the highest ID found in the file.

## Notes
- Sample fare: PKR 2,500
- Bus number: NBL-204
- Bus class: Executive AC
- Route: Islamabad to Lahore
- The application is a single-bus semester-project demonstration. Records are stored locally in a plain text file, not in a database.


## Embarcadero Dev-C++ 6.3

1. Extract the ZIP file.
2. Open Dev-C++ and choose **File → Open**.
3. Open `main.cpp`.
4. Choose **Execute → Compile & Run** (or press `F11`).
5. If the compiler does not use C++17 by default, open **Tools → Compiler Options** and add `-std=c++17` to the compiler command-line options.

The source also avoids the earlier namespace and `const`-correctness compile errors.
