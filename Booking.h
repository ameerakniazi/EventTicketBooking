#pragma once
#include <string>
using namespace std;

// class for one booking
class Booking
{
private:
    int bookingId;
    int eventId;
    string customer;
    string phone;
    int quantity;
    int amount;

public:
    Booking()
    {
        bookingId = 0;
        eventId = 0;
        quantity = 0;
        amount = 0;
    }

    Booking(int b, int e, string c, string p, int q, int a)
    {
        bookingId = b;
        eventId = e;
        customer = c;
        phone = p;
        quantity = q;
        amount = a;
    }

    int getBookingId() { return bookingId; }
    int getEventId() { return eventId; }
    string getCustomer() { return customer; }
    string getPhone() { return phone; }
    int getQuantity() { return quantity; }
    int getAmount() { return amount; }
};
