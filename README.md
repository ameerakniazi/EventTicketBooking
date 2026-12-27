# Event Management and Ticket Booking System

C++ project for managing events and booking tickets.

Team: Saadullah Zafar, Sarim Rashid, Ameer Niazi

## Features
- Add, search and delete events
- Book and cancel tickets
- View bookings of each event
- Revenue report
- Data is saved in events.txt and bookings.txt

## How to run
Works on Windows with any C++11 compiler.

**Easiest:** double click build_and_run.bat (it uses Visual Studio or g++, whichever is installed)

**g++ (MinGW, Dev-C++, Code::Blocks):**
```
g++ -std=c++11 main.cpp util.cpp TicketSystem.cpp -o app.exe -static -mwindows -lcomctl32
app.exe
```

**make (MSYS2 or WSL):**
```
bash install-libraries.sh
make
make run
```

**Visual Studio:** open EventTicketBooking.sln and press Ctrl+F5
