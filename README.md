# CS 210 Programming Languages – Portfolio

C++ projects from CS 210 at Southern New Hampshire University.

## Project Three – Corner Grocer Item Tracker
`Project-Three-Corner-Grocer/`

An item-tracking program for a grocery store. It reads a day's purchase records, counts how often each item was bought, and backs the counts up to `frequency.dat`. A menu lets the user look up one item, list every item with its count, or display a text histogram.

- `GroceryTracker` class that stores the counts in a `std::map<std::string, int>`
- File input and output with `ifstream` / `ofstream`
- Case-insensitive item lookup and full input validation

## Project Two – Airgead Banking
`Project-Two-Airgead-Banking/`

An investment calculator that shows how money grows with compound interest. The user enters an initial investment, monthly deposit, annual interest rate and number of years. The program prints year-end balances and earned interest, with and without the monthly deposits.

- `Banking` class with validated setters
- Month-by-month compound interest calculation
- Formatted reports using `iomanip`

## Building
Each project builds in Visual Studio or with g++:

```
g++ -std=c++17 -o grocer GroceryMain.cpp GroceryTracker.cpp
g++ -std=c++17 -o banking BankingMain.cpp Banking.cpp
```

The Corner Grocer program needs `CS210_Project_Three_Input_File.txt` in the folder it runs from.
