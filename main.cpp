#define _WIN32_IE 0x0600
#include <windows.h>
#include <commctrl.h>
#include "TicketSystem.h"

#ifdef _MSC_VER
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

// object of our system
TicketSystem sys;

// ids of the buttons and boxes
const int ID_TABS = 100;
const int ID_SEARCH = 201, ID_EVENT_TABLE = 202, ID_ADD_EVENT = 203, ID_DELETE_EVENT = 204;
const int ID_GO_BOOK = 205, ID_GO_BOOKINGS = 206;
const int ID_BOOK_EVENT = 301, ID_QUANTITY = 302, ID_BOOK = 303;
const int ID_FILTER = 401, ID_BOOKING_TABLE = 402, ID_CANCEL_BOOKING = 403;
const int ID_REVENUE_TABLE = 501;

// tab numbers
const int TAB_EVENTS = 0, TAB_BOOK = 1, TAB_BOOKINGS = 2, TAB_REVENUE = 3;
const int TAB_COUNT = 4;
const int MAX_CONTROLS = 30;

// all the controls of each tab
HWND controls[TAB_COUNT][MAX_CONTROLS];
int controlCount[TAB_COUNT] = { 0, 0, 0, 0 };

HWND mainWindow, tabs;
HFONT normalFont, titleFont;
HBRUSH backgroundBrush, headerBrush;

HWND searchBox, eventTable, nameBox, dateBox, venueBox, priceBox, seatsBox, eventStatus;
HWND bookEventList, customerBox, phoneBox, quantityBox, bookInfo;
HWND filterList, bookingTable, bookingStatus;
HWND revenueTable, revenueTotal;

// get text from a box
string getText(HWND box)
{
    char text[200];
    GetWindowTextA(box, text, 200);
    string s = text;
    while (s != "" && s[0] == ' ')
        s.erase(0, 1);
    while (s != "" && s[s.length() - 1] == ' ')
        s.erase(s.length() - 1);
    return s;
}

// put text in a box
void setText(HWND box, string text)
{
    SetWindowTextA(box, text.c_str());
}

// show a message
void showMessage(string text)
{
    MessageBoxA(mainWindow, text.c_str(), "Event Management System", MB_OK | MB_ICONINFORMATION);
}

// show an error
void showError(string text)
{
    MessageBoxA(mainWindow, text.c_str(), "Please check", MB_OK | MB_ICONWARNING);
}

// ask yes or no
bool askYesNo(string text)
{
    int answer = MessageBoxA(mainWindow, text.c_str(), "Are you sure?", MB_YESNO | MB_ICONQUESTION);
    if (answer == IDYES)
        return true;
    return false;
}

string moneyToText(double amount)
{
    return "Rs " + to_string((long long)amount);
}

// get todays date
Date getToday()
{
    SYSTEMTIME now;
    GetLocalTime(&now);
    Date today = { now.wDay, now.wMonth, now.wYear };
    return today;
}

// makes any control and saves it in the array
HWND createControl(int tab, const char type[], string text, DWORD style, int x, int y, int w, int h, int id)
{
    HWND control = CreateWindowA(type, text.c_str(), WS_CHILD | style, x, y, w, h,
        mainWindow, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    SendMessageA(control, WM_SETFONT, (WPARAM)normalFont, TRUE);

    controls[tab][controlCount[tab]] = control;
    controlCount[tab]++;
    return control;
}

HWND createLabel(int tab, string text, int x, int y, int w)
{
    return createControl(tab, "STATIC", text, 0, x, y, w, 20, 0);
}

HWND createButton(int tab, string text, int x, int y, int w, int id)
{
    return createControl(tab, "BUTTON", text, WS_TABSTOP, x, y, w, 34, id);
}

HWND createTextBox(int tab, int x, int y, int w, int maxLength, int id)
{
    HWND box = createControl(tab, "EDIT", "", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL, x, y, w, 26, id);
    SendMessageA(box, EM_SETLIMITTEXT, maxLength, 0);
    return box;
}

HWND createSpinBox(int tab, int x, int y, int w, int lowest, int highest, int start, int id)
{
    HWND box = createControl(tab, "EDIT", "", WS_BORDER | WS_TABSTOP | ES_NUMBER, x, y, w, 26, id);
    SendMessageA(box, EM_SETLIMITTEXT, 6, 0);

    HWND arrows = createControl(tab, UPDOWN_CLASSA, "", UDS_ALIGNRIGHT | UDS_SETBUDDYINT | UDS_ARROWKEYS | UDS_NOTHOUSANDS,
        0, 0, 0, 0, 0);
    SendMessageA(arrows, UDM_SETBUDDY, (WPARAM)box, 0);
    SendMessageA(arrows, UDM_SETRANGE32, lowest, highest);
    SendMessageA(arrows, UDM_SETPOS32, 0, start);
    return box;
}

HWND createDropDown(int tab, int x, int y, int w, int id)
{
    return createControl(tab, "COMBOBOX", "", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, x, y, w, 300, id);
}

// make a table
HWND createTable(int tab, int x, int y, int w, int h, int id)
{
    HWND table = createControl(tab, WC_LISTVIEWA, "", WS_BORDER | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        x, y, w, h, id);
    SendMessageA(table, LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    return table;
}

void addColumn(HWND table, int column, string title, int width)
{
    LVCOLUMNA c = {};
    c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    c.pszText = &title[0];
    c.cx = width;
    c.iSubItem = column;
    SendMessageA(table, LVM_INSERTCOLUMNA, column, (LPARAM)&c);
}

void setCell(HWND table, int row, int column, string text)
{
    LVITEMA item = {};
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.iSubItem = column;
    item.pszText = &text[0];

    // first column makes a new row
    if (column == 0)
        SendMessageA(table, LVM_INSERTITEMA, 0, (LPARAM)&item);
    else
        SendMessageA(table, LVM_SETITEMA, 0, (LPARAM)&item);
}

// get id of the selected row
int getSelectedId(HWND table)
{
    int row = (int)SendMessageA(table, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (row == -1)
        return -1;

    char text[20] = "";
    LVITEMA item = {};
    item.iSubItem = 0;
    item.pszText = text;
    item.cchTextMax = 20;
    SendMessageA(table, LVM_GETITEMTEXTA, row, (LPARAM)&item);
    return toNumber(text);
}

// functions for the drop down list
void addChoice(HWND list, string text, int eventId)
{
    int index = (int)SendMessageA(list, CB_ADDSTRING, 0, (LPARAM)text.c_str());
    SendMessageA(list, CB_SETITEMDATA, index, eventId);
}

int getChoice(HWND list)
{
    int index = (int)SendMessageA(list, CB_GETCURSEL, 0, 0);
    if (index == -1)
        return -1;
    return (int)SendMessageA(list, CB_GETITEMDATA, index, 0);
}

void selectChoice(HWND list, int eventId)
{
    int count = (int)SendMessageA(list, CB_GETCOUNT, 0, 0);
    int selected = 0;
    for (int i = 0; i < count; i++)
    {
        if ((int)SendMessageA(list, CB_GETITEMDATA, i, 0) == eventId)
            selected = i;
    }
    SendMessageA(list, CB_SETCURSEL, selected, 0);
}

// first tab
void createEventsTab()
{
    createLabel(TAB_EVENTS, "Search (name or venue)", 20, 116, 185);
    searchBox = createTextBox(TAB_EVENTS, 215, 112, 250, 40, ID_SEARCH);

    eventTable = createTable(TAB_EVENTS, 20, 150, 640, 390, ID_EVENT_TABLE);
    addColumn(eventTable, 0, "ID", 40);
    addColumn(eventTable, 1, "Event", 150);
    addColumn(eventTable, 2, "Date", 90);
    addColumn(eventTable, 3, "Venue", 160);
    addColumn(eventTable, 4, "Price", 85);
    addColumn(eventTable, 5, "Sold", 50);
    addColumn(eventTable, 6, "Left", 60);
    eventStatus = createLabel(TAB_EVENTS, "", 20, 550, 400);

    createLabel(TAB_EVENTS, "Event name", 685, 116, 270);
    nameBox = createTextBox(TAB_EVENTS, 685, 138, 270, 40, 0);
    createLabel(TAB_EVENTS, "Date", 685, 174, 270);
    dateBox = createControl(TAB_EVENTS, DATETIMEPICK_CLASSA, "", WS_TABSTOP, 685, 196, 270, 26, 0);
    SendMessageA(dateBox, DTM_SETFORMATA, 0, (LPARAM)"dd-MM-yyyy");
    createLabel(TAB_EVENTS, "Venue", 685, 232, 270);
    venueBox = createTextBox(TAB_EVENTS, 685, 254, 270, 40, 0);
    createLabel(TAB_EVENTS, "Ticket price (Rs)", 685, 290, 130);
    priceBox = createSpinBox(TAB_EVENTS, 685, 312, 125, 0, 100000, 500, 0);
    createLabel(TAB_EVENTS, "Total seats", 830, 290, 125);
    seatsBox = createSpinBox(TAB_EVENTS, 830, 312, 125, 1, 5000, 100, 0);
    createButton(TAB_EVENTS, "Add event", 685, 352, 270, ID_ADD_EVENT);

    createLabel(TAB_EVENTS, "For the event selected in the table:", 685, 416, 270);
    createButton(TAB_EVENTS, "Book tickets", 685, 440, 130, ID_GO_BOOK);
    createButton(TAB_EVENTS, "View bookings", 825, 440, 130, ID_GO_BOOKINGS);
    createButton(TAB_EVENTS, "Delete event", 685, 482, 270, ID_DELETE_EVENT);
}

// second tab
void createBookTab()
{
    createLabel(TAB_BOOK, "Event", 290, 130, 400);
    bookEventList = createDropDown(TAB_BOOK, 290, 152, 400, ID_BOOK_EVENT);
    createLabel(TAB_BOOK, "Customer name", 290, 194, 400);
    customerBox = createTextBox(TAB_BOOK, 290, 216, 400, 40, 0);
    createLabel(TAB_BOOK, "Phone number", 290, 258, 400);
    phoneBox = createTextBox(TAB_BOOK, 290, 280, 400, 13, 0);
    createLabel(TAB_BOOK, "Number of tickets", 290, 322, 400);
    quantityBox = createSpinBox(TAB_BOOK, 290, 344, 120, 1, 5000, 1, ID_QUANTITY);
    bookInfo = createLabel(TAB_BOOK, "", 290, 388, 400);
    createButton(TAB_BOOK, "Book tickets", 290, 420, 400, ID_BOOK);
}

// third tab
void createBookingsTab()
{
    createLabel(TAB_BOOKINGS, "Show bookings of", 20, 116, 150);
    filterList = createDropDown(TAB_BOOKINGS, 175, 112, 330, ID_FILTER);

    bookingTable = createTable(TAB_BOOKINGS, 20, 150, 935, 390, ID_BOOKING_TABLE);
    addColumn(bookingTable, 0, "Booking ID", 105);
    addColumn(bookingTable, 1, "Event", 220);
    addColumn(bookingTable, 2, "Customer", 220);
    addColumn(bookingTable, 3, "Phone", 150);
    addColumn(bookingTable, 4, "Tickets", 80);
    addColumn(bookingTable, 5, "Amount paid", 140);
    bookingStatus = createLabel(TAB_BOOKINGS, "", 20, 556, 600);
    createButton(TAB_BOOKINGS, "Cancel selected booking", 735, 548, 220, ID_CANCEL_BOOKING);
}

// fourth tab
void createRevenueTab()
{
    createLabel(TAB_REVENUE, "Revenue report for each event", 20, 116, 400);
    revenueTable = createTable(TAB_REVENUE, 20, 150, 935, 390, ID_REVENUE_TABLE);
    addColumn(revenueTable, 0, "ID", 50);
    addColumn(revenueTable, 1, "Event", 230);
    addColumn(revenueTable, 2, "Date", 110);
    addColumn(revenueTable, 3, "Ticket price", 120);
    addColumn(revenueTable, 4, "Bookings", 90);
    addColumn(revenueTable, 5, "Tickets sold", 140);
    addColumn(revenueTable, 6, "Revenue", 160);
    revenueTotal = createLabel(TAB_REVENUE, "", 20, 556, 600);
}

// show events in the table
void refreshEvents()
{
    string search = getText(searchBox);
    int row = 0;

    SendMessageA(eventTable, LVM_DELETEALLITEMS, 0, 0);
    for (int i = 0; i < sys.getEventCount(); i++)
    {
        Event* e = sys.getEvent(i);
        if (sys.matchesSearch(e, search) == false)
            continue;

        setCell(eventTable, row, 0, to_string(e->getId()));
        setCell(eventTable, row, 1, e->getName());
        setCell(eventTable, row, 2, dateToText(e->getDate()));
        setCell(eventTable, row, 3, e->getVenue());
        setCell(eventTable, row, 4, moneyToText(e->getPrice()));
        setCell(eventTable, row, 5, to_string(e->getSeatsSold()));
        setCell(eventTable, row, 6, to_string(e->getSeatsLeft()));
        row++;
    }
    setText(eventStatus, "Showing " + to_string(row) + " of " + to_string(sys.getEventCount()) + " events");
}

// show seats left and total price
void refreshBookInfo()
{
    Event* e = sys.findEvent(getChoice(bookEventList));
    int quantity = toNumber(getText(quantityBox));

    if (e == NULL)
        setText(bookInfo, "There are no events yet.");
    else
    {
        string text = to_string(e->getSeatsLeft()) + " seats left   |   " + moneyToText(e->getPrice()) + " each";
        if (quantity > 0)
            text += "   |   Total: " + moneyToText((double)quantity * e->getPrice());
        setText(bookInfo, text);
    }
}

void refreshDropDowns()
{
    int bookChoice = getChoice(bookEventList);
    int filterChoice = getChoice(filterList);

    SendMessageA(bookEventList, CB_RESETCONTENT, 0, 0);
    SendMessageA(filterList, CB_RESETCONTENT, 0, 0);
    addChoice(filterList, "All events", 0);

    for (int i = 0; i < sys.getEventCount(); i++)
    {
        Event* e = sys.getEvent(i);
        string text = e->getName() + "  (" + dateToText(e->getDate()) + ")";
        addChoice(bookEventList, text, e->getId());
        addChoice(filterList, text, e->getId());
    }
    selectChoice(bookEventList, bookChoice);
    selectChoice(filterList, filterChoice);
    refreshBookInfo();
}

// show bookings in the table
void refreshBookings()
{
    int filter = getChoice(filterList);
    int row = 0;
    int tickets = 0;

    SendMessageA(bookingTable, LVM_DELETEALLITEMS, 0, 0);
    for (int i = 0; i < sys.getBookingCount(); i++)
    {
        Booking* b = sys.getBooking(i);
        if (filter > 0 && b->getEventId() != filter)
            continue;

        setCell(bookingTable, row, 0, to_string(b->getBookingId()));
        setCell(bookingTable, row, 1, sys.findEvent(b->getEventId())->getName());
        setCell(bookingTable, row, 2, b->getCustomer());
        setCell(bookingTable, row, 3, b->getPhone());
        setCell(bookingTable, row, 4, to_string(b->getQuantity()));
        setCell(bookingTable, row, 5, moneyToText(b->getAmount()));
        tickets += b->getQuantity();
        row++;
    }
    setText(bookingStatus, "Bookings: " + to_string(row) + "     Tickets: " + to_string(tickets));
}

// show revenue of each event
void refreshRevenue()
{
    double total = 0;
    SendMessageA(revenueTable, LVM_DELETEALLITEMS, 0, 0);
    for (int i = 0; i < sys.getEventCount(); i++)
    {
        Event* e = sys.getEvent(i);
        setCell(revenueTable, i, 0, to_string(e->getId()));
        setCell(revenueTable, i, 1, e->getName());
        setCell(revenueTable, i, 2, dateToText(e->getDate()));
        setCell(revenueTable, i, 3, moneyToText(e->getPrice()));
        setCell(revenueTable, i, 4, to_string(sys.countBookings(e->getId())));
        setCell(revenueTable, i, 5, to_string(e->getSeatsSold()) + " of " + to_string(e->getTotalSeats()));
        double revenue = sys.getRevenue(e->getId(), 0);
        setCell(revenueTable, i, 6, moneyToText(revenue));
        total += revenue;
    }
    setText(revenueTotal, "Total revenue: " + moneyToText(total));
}

void refreshEverything()
{
    refreshEvents();
    refreshDropDowns();
    refreshBookings();
    refreshRevenue();
}

// save to file and update the screen
void saveAndRefresh()
{
    if (sys.saveData() == false)
        showError("The data could not be saved. Is the project folder read-only?");
    refreshEverything();
}

// show one tab and hide the others
void showTab(int tab)
{
    SendMessageA(tabs, TCM_SETCURSEL, tab, 0);
    for (int t = 0; t < TAB_COUNT; t++)
    {
        for (int i = 0; i < controlCount[t]; i++)
        {
            if (t == tab)
                ShowWindow(controls[t][i], SW_SHOW);
            else
                ShowWindow(controls[t][i], SW_HIDE);
        }
    }
}

// add event button
void addEventClicked()
{
    SYSTEMTIME picked = {};
    SendMessageA(dateBox, DTM_GETSYSTEMTIME, 0, (LPARAM)&picked);
    Date date = { picked.wDay, picked.wMonth, picked.wYear };

    string error = sys.addEvent(getText(nameBox), date, getText(venueBox),
        toNumber(getText(priceBox)), toNumber(getText(seatsBox)), getToday());
    if (error != "")
    {
        showError(error);
        return;
    }

    setText(nameBox, "");
    setText(venueBox, "");
    setText(searchBox, "");
    saveAndRefresh();
    showMessage("Event added.");
}

// delete event button
void deleteEventClicked()
{
    Event* e = sys.findEvent(getSelectedId(eventTable));
    if (e == NULL)
    {
        showError("Select an event in the table first.");
        return;
    }
    if (sys.countBookings(e->getId()) == 0)
    {
        if (askYesNo("Delete " + e->getName() + "?") == false)
            return;
    }

    string error = sys.deleteEvent(e->getId());
    if (error != "")
        showError(error);
    else
        saveAndRefresh();
}

void goToTab(int tab, HWND list)
{
    int eventId = getSelectedId(eventTable);
    if (eventId == -1)
    {
        showError("Select an event in the table first.");
        return;
    }
    selectChoice(list, eventId);
    refreshBookInfo();
    refreshBookings();
    showTab(tab);
}

// book tickets button
void bookClicked()
{
    int bookingId = 0;
    Event* e = sys.findEvent(getChoice(bookEventList));
    int quantity = toNumber(getText(quantityBox));

    string error = sys.bookTickets(getChoice(bookEventList), getText(customerBox),
        getText(phoneBox), quantity, getToday(), bookingId);
    if (error != "")
    {
        showError(error);
        return;
    }

    setText(customerBox, "");
    setText(phoneBox, "");
    setText(quantityBox, "1");
    saveAndRefresh();
    showMessage("Booking confirmed!\n\nBooking ID: " + to_string(bookingId) + "\nEvent: " + e->getName()
        + "\nTickets: " + to_string(quantity) + "\nTotal: " + moneyToText((double)quantity * e->getPrice()));
}

// cancel booking button
void cancelBookingClicked()
{
    int bookingId = getSelectedId(bookingTable);
    if (bookingId == -1)
    {
        showError("Select a booking in the table first.");
        return;
    }
    if (askYesNo("Cancel booking number " + to_string(bookingId) + "?") == false)
        return;

    string error = sys.cancelBooking(bookingId);
    if (error != "")
        showError(error);
    else
        saveAndRefresh();
}

// blue bar on top
void drawHeader(HDC screen)
{
    RECT header = { 0, 0, 975, 58 };
    FillRect(screen, &header, headerBrush);

    SetBkMode(screen, TRANSPARENT);
    SetTextColor(screen, RGB(255, 255, 255));
    SelectObject(screen, titleFont);
    string title = "Event Management and Ticket Booking System";
    TextOutA(screen, 20, 14, title.c_str(), (int)title.length());
}

// runs when something is clicked
LRESULT CALLBACK windowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    int id = LOWORD(wParam);
    int action = HIWORD(wParam);

    switch (message)
    {
    case WM_COMMAND:
        switch (id)
        {
        case ID_ADD_EVENT:
            addEventClicked();
            break;
        case ID_DELETE_EVENT:
            deleteEventClicked();
            break;
        case ID_GO_BOOK:
            goToTab(TAB_BOOK, bookEventList);
            break;
        case ID_GO_BOOKINGS:
            goToTab(TAB_BOOKINGS, filterList);
            break;
        case ID_BOOK:
            bookClicked();
            break;
        case ID_CANCEL_BOOKING:
            cancelBookingClicked();
            break;
        case ID_SEARCH:
            if (action == EN_CHANGE)
                refreshEvents();
            break;
        case ID_BOOK_EVENT:
            if (action == CBN_SELCHANGE)
                refreshBookInfo();
            break;
        case ID_QUANTITY:
            if (action == EN_CHANGE)
                refreshBookInfo();
            break;
        case ID_FILTER:
            if (action == CBN_SELCHANGE)
                refreshBookings();
            break;
        }
        return 0;

    case WM_NOTIFY:
        if (((NMHDR*)lParam)->code == TCN_SELCHANGE)
            showTab((int)SendMessageA(tabs, TCM_GETCURSEL, 0, 0));
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT paint;
        HDC screen = BeginPaint(window, &paint);
        drawHeader(screen);
        EndPaint(window, &paint);
        return 0;
    }

    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wParam, TRANSPARENT);
        return (LRESULT)backgroundBrush;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}

// program starts here
int WINAPI WinMain(HINSTANCE program, HINSTANCE, LPSTR, int)
{
    // load saved data
    sys.loadData();

    INITCOMMONCONTROLSEX parts = { sizeof(parts), ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES | ICC_DATE_CLASSES | ICC_UPDOWN_CLASS };
    InitCommonControlsEx(&parts);

    normalFont = CreateFontA(18, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
    titleFont = CreateFontA(28, 0, 0, 0, FW_BOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
    backgroundBrush = CreateSolidBrush(RGB(240, 244, 248));
    headerBrush = CreateSolidBrush(RGB(30, 64, 110));

    WNDCLASSA windowType = {};
    windowType.lpfnWndProc = windowProcedure;
    windowType.hInstance = program;
    windowType.lpszClassName = "TicketWindow";
    windowType.hbrBackground = backgroundBrush;
    windowType.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&windowType);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    RECT size = { 0, 0, 975, 595 };
    AdjustWindowRect(&size, style, FALSE);
    int width = size.right - size.left;
    int height = size.bottom - size.top;

    RECT screenArea;
    SystemParametersInfoA(SPI_GETWORKAREA, 0, &screenArea, 0);
    int x = screenArea.left + (screenArea.right - screenArea.left - width) / 2;
    int y = screenArea.top + (screenArea.bottom - screenArea.top - height) / 2;
    if (y < screenArea.top)
        y = screenArea.top;

    mainWindow = CreateWindowA("TicketWindow", "Event Management and Ticket Booking System", style,
        x, y, width, height, NULL, NULL, program, NULL);

    tabs = CreateWindowA(WC_TABCONTROLA, "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | TCS_FIXEDWIDTH, 20, 68, 935, 30,
        mainWindow, (HMENU)(INT_PTR)ID_TABS, program, NULL);
    SendMessageA(tabs, WM_SETFONT, (WPARAM)normalFont, TRUE);
    SendMessageA(tabs, TCM_SETITEMSIZE, 0, MAKELPARAM(150, 28));
    char titles[TAB_COUNT][20] = { "Events", "Book Tickets", "Bookings", "Revenue Report" };
    for (int i = 0; i < TAB_COUNT; i++)
    {
        TCITEMA item = {};
        item.mask = TCIF_TEXT;
        item.pszText = titles[i];
        SendMessageA(tabs, TCM_INSERTITEMA, i, (LPARAM)&item);
    }

    createEventsTab();
    createBookTab();
    createBookingsTab();
    createRevenueTab();
    refreshEverything();
    showTab(TAB_EVENTS);
    ShowWindow(mainWindow, SW_SHOW);

    // keep running until the window is closed
    MSG message;
    while (GetMessageA(&message, NULL, 0, 0) > 0)
    {
        if (!IsDialogMessageA(mainWindow, &message))
        {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
    }
    return 0;
}
