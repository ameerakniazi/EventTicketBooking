#pragma once
#include <string>
using namespace std;

struct Date
{
    int day, month, year;
};

// class for one event
class Event
{
private:
    int id;
    string name;
    Date date;
    string venue;
    int price;
    int totalSeats;
    int seatsSold;

public:
    Event()
    {
        id = 0;
        date = { 1, 1, 2000 };
        price = 0;
        totalSeats = 0;
        seatsSold = 0;
    }

    Event(int i, string n, Date d, string v, int p, int total, int sold)
    {
        id = i;
        name = n;
        date = d;
        venue = v;
        price = p;
        totalSeats = total;
        seatsSold = sold;
    }

    int getId() { return id; }
    string getName() { return name; }
    Date getDate() { return date; }
    string getVenue() { return venue; }
    int getPrice() { return price; }
    int getTotalSeats() { return totalSeats; }
    int getSeatsSold() { return seatsSold; }
    int getSeatsLeft() { return totalSeats - seatsSold; }
    void setSeatsSold(int s) { seatsSold = s; }
};
