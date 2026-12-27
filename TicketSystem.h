#pragma once
#include "Event.h"
#include "Booking.h"

const int MAX_EVENTS = 100;
const int MAX_BOOKINGS = 1000;

int toNumber(string text);
string dateToText(Date d);

// main class, has all events and bookings
class TicketSystem
{
private:
    Event events[MAX_EVENTS];
    Booking bookings[MAX_BOOKINGS];
    int eventCount;
    int bookingCount;

    void changeSeats(int eventId, int change);
    void sortEvents();

public:
    TicketSystem();

    int getEventCount();
    int getBookingCount();
    Event* getEvent(int i);
    Booking* getBooking(int i);
    Event* findEvent(int id);

    bool matchesSearch(Event* e, string search);
    string addEvent(string name, Date date, string venue, int price, int seats, Date today);
    string deleteEvent(int id);
    string bookTickets(int eventId, string customer, string phone, int quantity, Date today, int& newId);
    string cancelBooking(int id);

    int countBookings(int eventId);
    double getRevenue(int eventId, int i);

    bool saveData();
    void loadData();
};
