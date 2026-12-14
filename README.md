# CS 210 Programming Languages – Portfolio

C++ projects from CS 210 at Southern New Hampshire University.

## Project Three – Corner Grocer Item Tracker
`Project-Three-Corner-Grocer/`

An item-tracking program for a grocery store. It reads a day's purchase records, counts how often each item was bought, and backs the counts up to `frequency.dat`. A menu lets the user look up one item, list every item with its count, or display a text histogram.

- `GroceryTracker` class that stores the counts in a `std::map<std::string, int>`
- File input and output with `ifstream` / `ofstream`
- Case-insensitive item lookup and full input validation

## Building
Builds in Visual Studio or with g++:

```
g++ -std=c++17 -o grocer GroceryMain.cpp GroceryTracker.cpp
```

The program needs `CS210_Project_Three_Input_File.txt` in the folder it runs from.
