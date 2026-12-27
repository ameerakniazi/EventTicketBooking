#include "util.h"
#include "TicketSystem.h"

#ifdef _MSC_VER
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

HWND mainWindow;
HFONT normalFont;

// all the controls of each tab
HWND controls[TAB_COUNT][MAX_CONTROLS];
int controlCount[TAB_COUNT] = { 0, 0, 0, 0 };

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
