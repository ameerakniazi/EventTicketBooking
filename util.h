#pragma once
#define _WIN32_IE 0x0600
#include <windows.h>
#include <commctrl.h>
#include <string>
#include "Event.h"
using namespace std;

const int TAB_COUNT = 4;
const int MAX_CONTROLS = 30;

// these are made in util.cpp
extern HWND mainWindow;
extern HFONT normalFont;
extern HWND controls[TAB_COUNT][MAX_CONTROLS];
extern int controlCount[TAB_COUNT];

// text and messages
string getText(HWND box);
void setText(HWND box, string text);
void showMessage(string text);
void showError(string text);
bool askYesNo(string text);
string moneyToText(double amount);
Date getToday();

// making labels, buttons and boxes
HWND createControl(int tab, const char type[], string text, DWORD style, int x, int y, int w, int h, int id);
HWND createLabel(int tab, string text, int x, int y, int w);
HWND createButton(int tab, string text, int x, int y, int w, int id);
HWND createTextBox(int tab, int x, int y, int w, int maxLength, int id);
HWND createSpinBox(int tab, int x, int y, int w, int lowest, int highest, int start, int id);
HWND createDropDown(int tab, int x, int y, int w, int id);

// tables
HWND createTable(int tab, int x, int y, int w, int h, int id);
void addColumn(HWND table, int column, string title, int width);
void setCell(HWND table, int row, int column, string text);
int getSelectedId(HWND table);

// drop down lists
void addChoice(HWND list, string text, int eventId);
int getChoice(HWND list);
void selectChoice(HWND list, int eventId);
