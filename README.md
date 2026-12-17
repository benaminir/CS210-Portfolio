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

## Reflection

**Summarize the project and what problem it was solving.**

The Corner Grocer program reads a store's daily purchase records and counts how many times each item was bought. The user can look up one item, list all the items with their counts, or see a histogram, so the store can tell what sells the most.

**What did you do particularly well?**

I am proud that I managed to follow the community coding standards properly. It's easy to just turn our thoughts into code, but adding proper inline comments and keeping the ideas organized and easy to follow takes more care. I focused on that carefully in this class.

**Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?**

I would build on the base that is already there by adding more options to the menu, like adding new items, searching the purchase history, and keeping track of clients and transactions. This would make the program more useful for the store, because right now it only reads one file and counts the items. If I stored client information, I would also need to keep it secure by saving only what the store needs, requiring a login to see it, and encrypting the file instead of saving it as plain text like the item counts are now.

**Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?**

The most challenging part for me was splitting the code into separate files and understanding exactly what goes where. Watching the instructor's videos and following his starter files helped me a lot with organizing my code and working through problems and misunderstandings. I still want to explore all of the topics from this class more, but this is the one I need to practice the most.

**What skills from this project will be particularly transferable to other projects or course work?**

Writing clear comments and keeping my code organized will help me in any other course or project, whatever the language.

**How did you make this program maintainable, readable, and adaptable?**

I used comments to explain each function and clear names for the variables. The class is in its own files, separate from the menu, and values like the file names and column widths are constants, so they only need to be changed in one place.

*I used Claude (AI) to support my work on this project and to brainstorm and edit this reflection.*
