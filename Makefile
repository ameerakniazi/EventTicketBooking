# make        -> builds the app
# make run    -> builds and opens it
# make clean  -> deletes the built files

CXX = g++

# on Linux or WSL use the g++ that makes Windows apps
ifeq ($(shell uname -s),Linux)
CXX = x86_64-w64-mingw32-g++
endif

CXXFLAGS = -std=c++11 -Wall
LIBS = -static -mwindows -lcomctl32
OBJS = main.o util.o TicketSystem.o
TARGET = EventTicketBooking.exe

$(TARGET): $(OBJS)
	$(CXX) -o $(TARGET) $(OBJS) $(LIBS)

main.o: main.cpp util.h TicketSystem.h Event.h Booking.h
util.o: util.cpp util.h TicketSystem.h Event.h Booking.h
TicketSystem.o: TicketSystem.cpp TicketSystem.h Event.h Booking.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
