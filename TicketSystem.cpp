#include "TicketSystem.h"
#include <fstream>
#include <iomanip>

// change string to number
int toNumber(string text)
{
    if (text == "" || text.length() > 9)
        return -1;

    int num = 0;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return -1;
        num = num * 10 + (text[i] - '0');
    }
    return num;
}

// make date like 15-01-2027
string dateToText(Date d)
{
    string text = "";
    if (d.day < 10)
        text += "0";
    text += to_string(d.day) + "-";
    if (d.month < 10)
        text += "0";
    text += to_string(d.month) + "-" + to_string(d.year);
    return text;
}

// makes it easy to compare dates
int dateToNumber(Date d)
{
    return d.year * 10000 + d.month * 100 + d.day;
}

// change to small letters
string toLower(string text)
{
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] + 32;
    }
    return text;
}

// name should only have letters
bool checkName(string name)
{
    if (name.length() < 2 || name[0] == ' ')
        return false;

    for (int i = 0; i < (int)name.length(); i++)
    {
        char c = name[i];
        bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        if (!letter && c != ' ' && c != '.' && c != '-' && c != '\'')
            return false;
    }
    return true;
}

// phone should only have digits
bool checkPhone(string phone)
{
    int start = 0;
    if (phone != "" && phone[0] == '+')
        start = 1;

    int digits = phone.length() - start;
    if (digits < 10 || digits > 12)
        return false;

    for (int i = start; i < (int)phone.length(); i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
            return false;
    }
    return true;
}

TicketSystem::TicketSystem()
{
    eventCount = 0;
    bookingCount = 0;
}

int TicketSystem::getEventCount() { return eventCount; }
int TicketSystem::getBookingCount() { return bookingCount; }
Event* TicketSystem::getEvent(int i) { return &events[i]; }
Booking* TicketSystem::getBooking(int i) { return &bookings[i]; }

// find event by id
Event* TicketSystem::findEvent(int id)
{
    for (int i = 0; i < eventCount; i++)
    {
        if (events[i].getId() == id)
            return &events[i];
    }
    return NULL;
}

// search by name or venue
bool TicketSystem::matchesSearch(Event* e, string search)
{
    search = toLower(search);
    if (toLower(e->getName()).find(search) != string::npos)
        return true;
    if (toLower(e->getVenue()).find(search) != string::npos)
        return true;
    return false;
}

// bubble sort by date
void TicketSystem::sortEvents()
{
    for (int i = 0; i < eventCount - 1; i++)
    {
        for (int j = 0; j < eventCount - 1 - i; j++)
        {
            if (dateToNumber(events[j].getDate()) > dateToNumber(events[j + 1].getDate()))
            {
                Event temp = events[j];
                events[j] = events[j + 1];
                events[j + 1] = temp;
            }
        }
    }
}

// add a new event
string TicketSystem::addEvent(string name, Date date, string venue, int price, int seats, Date today)
{
    if (name == "")
        return "Please enter the event name.";
    if (venue == "")
        return "Please enter the venue.";
    if (name.find('|') != string::npos || venue.find('|') != string::npos)
        return "The | character is not allowed.";
    if (dateToNumber(date) < dateToNumber(today))
        return "The event date has already passed.";
    if (price < 0 || price > 100000)
        return "Price must be from 0 to 100000.";
    if (seats < 1 || seats > 5000)
        return "Seats must be from 1 to 5000.";
    if (eventCount == MAX_EVENTS)
        return "The event list is full.";

    // find the next id
    int id = 1;
    for (int i = 0; i < eventCount; i++)
    {
        if (events[i].getId() >= id)
            id = events[i].getId() + 1;
    }

    events[eventCount] = Event(id, name, date, venue, price, seats, 0);
    eventCount++;
    sortEvents();
    return "";
}

// delete an event
string TicketSystem::deleteEvent(int id)
{
    if (countBookings(id) > 0)
        return "This event still has bookings. Cancel them first.";

    for (int i = 0; i < eventCount; i++)
    {
        if (events[i].getId() == id)
        {
            // move the others back
            for (int j = i; j < eventCount - 1; j++)
                events[j] = events[j + 1];
            eventCount--;
            return "";
        }
    }
    return "Event not found.";
}

// change the sold seats
void TicketSystem::changeSeats(int eventId, int change)
{
    Event* e = findEvent(eventId);
    if (e != NULL)
        e->setSeatsSold(e->getSeatsSold() + change);
}

// book tickets
string TicketSystem::bookTickets(int eventId, string customer, string phone, int quantity, Date today, int& newId)
{
    Event* e = findEvent(eventId);

    if (e == NULL)
        return "Please choose an event.";
    if (checkName(customer) == false)
        return "Please enter a valid name (letters only).";
    if (checkPhone(phone) == false)
        return "Please enter a valid phone number (10 to 12 digits).";
    if (quantity < 1)
        return "Tickets must be at least 1.";
    if (dateToNumber(e->getDate()) < dateToNumber(today))
        return "This event has already happened.";
    if (quantity > e->getSeatsLeft())
        return "Not enough seats. Only " + to_string(e->getSeatsLeft()) + " left.";
    if (bookingCount == MAX_BOOKINGS)
        return "The booking list is full.";

    newId = 1;
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].getBookingId() >= newId)
            newId = bookings[i].getBookingId() + 1;
    }

    bookings[bookingCount] = Booking(newId, eventId, customer, phone, quantity, quantity * e->getPrice());
    bookingCount++;
    changeSeats(eventId, quantity);
    return "";
}

// cancel a booking
string TicketSystem::cancelBooking(int id)
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].getBookingId() == id)
        {
            changeSeats(bookings[i].getEventId(), -bookings[i].getQuantity());
            for (int j = i; j < bookingCount - 1; j++)
                bookings[j] = bookings[j + 1];
            bookingCount--;
            return "";
        }
    }
    return "Booking not found.";
}

// count bookings of one event
int TicketSystem::countBookings(int eventId)
{
    int count = 0;
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].getEventId() == eventId)
            count++;
    }
    return count;
}

// total money of one event (recursion)
double TicketSystem::getRevenue(int eventId, int i)
{
    if (i == bookingCount)
        return 0;
    if (bookings[i].getEventId() == eventId)
        return bookings[i].getAmount() + getRevenue(eventId, i + 1);
    return getRevenue(eventId, i + 1);
}

// save everything in files
bool TicketSystem::saveData()
{
    ofstream file1("events.txt");
    for (int i = 0; i < eventCount; i++)
    {
        Date d = events[i].getDate();
        file1 << events[i].getId() << "|" << events[i].getName() << "|";
        file1 << setfill('0') << setw(2) << d.day << "|" << setw(2) << d.month << "|" << d.year << "|";
        file1 << events[i].getVenue() << "|" << events[i].getPrice() << "|";
        file1 << events[i].getTotalSeats() << "|" << events[i].getSeatsSold() << endl;
    }

    ofstream file2("bookings.txt");
    for (int i = 0; i < bookingCount; i++)
    {
        file2 << bookings[i].getBookingId() << "|" << bookings[i].getEventId() << "|";
        file2 << bookings[i].getCustomer() << "|" << bookings[i].getPhone() << "|";
        file2 << bookings[i].getQuantity() << "|" << bookings[i].getAmount() << endl;
    }

    return file1.good() && file2.good();
}

// read everything from files
void TicketSystem::loadData()
{
    string id, name, day, month, year, venue, price, seats, sold;
    string eventId, phone, quantity, amount;

    ifstream file1("events.txt");
    while (eventCount < MAX_EVENTS && getline(file1, id, '|'))
    {
        getline(file1, name, '|');
        getline(file1, day, '|');
        getline(file1, month, '|');
        getline(file1, year, '|');
        getline(file1, venue, '|');
        getline(file1, price, '|');
        getline(file1, seats, '|');
        getline(file1, sold);

        if (toNumber(id) < 1 || toNumber(seats) < 1)
            continue;

        Date d = { toNumber(day), toNumber(month), toNumber(year) };
        events[eventCount] = Event(toNumber(id), name, d, venue, toNumber(price), toNumber(seats), toNumber(sold));
        eventCount++;
    }

    ifstream file2("bookings.txt");
    while (bookingCount < MAX_BOOKINGS && getline(file2, id, '|'))
    {
        getline(file2, eventId, '|');
        getline(file2, name, '|');
        getline(file2, phone, '|');
        getline(file2, quantity, '|');
        getline(file2, amount);

        if (findEvent(toNumber(eventId)) == NULL)
            continue;

        bookings[bookingCount] = Booking(toNumber(id), toNumber(eventId), name, phone, toNumber(quantity), toNumber(amount));
        bookingCount++;
    }

    sortEvents();
}
