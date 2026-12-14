/*
* Nir Ben Ami
* Project Three - Corner Grocer
* GroceryMain.cpp
* Purpose: This program analyzes the Corner Grocer's daily purchase records
* so the store can see how often each produce item is purchased. When it
* starts, it counts every item in the input file and backs the counts up to
* frequency.dat. A menu then lets the user look up one item, list every
* item with its count, display a histogram or exit.
*/
#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include "GroceryTracker.h"

using namespace std;

const int SENTINEL{ 4 };	//menu option that exits the program

// Displays the menu options.
void DisplayMenu();

// Calls the function that matches the user's menu selection.
void ProcessSelection(int selection, const GroceryTracker& tracker);

// Asks for an item name and displays how many times it was purchased.
void SearchForItem(const GroceryTracker& tracker);

// Gets any whole number from the user.
int getInteger(const string& prompt);

// Gets a whole number that must be between minValue and maxValue.
int getInteger(const string& prompt, const int minValue, const int maxValue);

// Gets an item name that contains only letters.
string getItemName(const string& prompt);

// Reads one line of input and removes trailing spaces.
string readLine();


int main() {

	GroceryTracker cornerGrocer;	//create an instance of the grocery tracker class
	int selection{ 0 };				//menu option chosen by the user

	try {
		cornerGrocer.Initialize();	//read the records and create frequency.dat before the menu is shown

		//show the menu and process selections until the user chooses to exit
		do {
			DisplayMenu();
			selection = getInteger("Enter your selection", 1, SENTINEL);
			ProcessSelection(selection, cornerGrocer);
		} while (selection != SENTINEL);
	} //try
	catch (const exception& error) {
		//exit gracefully with a message instead of crashing
		cerr << endl << "The program has to close: " << error.what() << endl;
		return EXIT_FAILURE;
	} //catch

	return EXIT_SUCCESS;
} //main

void DisplayMenu()
{
	/*
	* This function displays the Corner Grocer menu.
	* SENTINEL is used for the exit option so the menu only needs to change in one place.
	*/
	cout << endl;
	cout << "********** Corner Grocer **********" << endl;
	cout << "1 - Look up how often an item was purchased" << endl;
	cout << "2 - List every item with its purchase count" << endl;
	cout << "3 - Display a histogram of all items" << endl;
	cout << SENTINEL << " - Exit" << endl;
	cout << "***********************************" << endl;
} //DisplayMenu

void ProcessSelection(int selection, const GroceryTracker& tracker)
{
	/*
	* This function runs the menu option the user selected.
	* The selection has already been validated by getInteger().
	*/
	switch (selection) {
	case 1:
		SearchForItem(tracker);			//option 1 - frequency of one item
		break;
	case 2:
		tracker.PrintFrequencies();		//option 2 - every item and its count
		break;
	case 3:
		tracker.PrintHistogram();		//option 3 - histogram of every item
		break;
	case SENTINEL:
		cout << endl << "Thank you for using the Corner Grocer item tracker. Goodbye!" << endl;
		break;
	default:
		cout << "\aInvalid selection - Please try again." << endl;	//should not happen - included for safety
		break;
	} //switch
} //ProcessSelection

void SearchForItem(const GroceryTracker& tracker)
{
	/*
	* This function asks the user for an item and displays how many times
	* that item was purchased. If the item was not purchased, the user is told so.
	*/
	string itemName{ "" };	//item the user wants to look up
	int frequency{ 0 };		//number of times the item was purchased

	itemName = getItemName("Enter the item to look for: ");
	frequency = tracker.GetItemFrequency(itemName);

	//a count of 0 means the item is not in the purchase records
	if (frequency == 0) {
		cout << endl << itemName << " was not purchased today." << endl;
	}
	else {
		cout << endl << itemName << ": " << frequency << endl;
	} //if
} //SearchForItem

/*
	Purpose:
	Reads one complete line from the keyboard.

	std::ws removes leading whitespace before getline() stores the input, so
	pressing Enter on an empty line simply waits for more input. Trailing
	spaces, tabs and carriage returns are removed so "123 " is accepted as "123".

	Throws:
		runtime_error if the input stream has closed (for example end of file),
		so the program can exit gracefully instead of looping forever.

	Returns:
		The line entered by the user without leading or trailing whitespace.
*/
string readLine()
{
	string input{ "" };	//stores the complete line of input entered by the user

	if (!getline(cin >> ws, input)) {
		throw runtime_error("No more input is available.");
	} //if

	input.erase(input.find_last_not_of(" \t\r") + 1);	//remove trailing whitespace
	return input;
} //readLine

/*
	Purpose:
	Prompts the user to enter an integer and continues prompting until valid
	input is received.

	The function validates the input in four steps:
		1. Verifies that the input string is not empty.
		2. Verifies that the first character is a digit or a sign so that
		   invalid leading characters are rejected.
		3. Uses try/catch around stoi() so input such as "+" or a number that
		   is too large shows a message instead of crashing the program.
		4. Uses the pos argument of stoi() to verify that the entire string
		   was converted. If pos does not equal the length of the string,
		   trailing invalid characters were found (for example "12abc").

	Parameter:
		prompt - The message displayed to the user requesting input.

	Returns:
		A valid integer entered by the user.
*/
int getInteger(const string& prompt)
{
	string input{ "" };		//stores the complete line of input entered by the user
	size_t pos{ 0 };			//stores the position of the first character not converted by stoi()
	int number{ 0 };			//stores the integer after the string has been converted
	bool validInput{ false };	//controls the input-validation loop

	do {
		cout << prompt;
		input = readLine();	//read the entire line of input

		//make sure the user entered something before accessing input[0]
		if (input.empty()) {
			cout << "\aInput is empty - Please try again." << endl;
			continue;
		} //if

		//the first character must be a digit or a sign
		if (!isdigit(static_cast<unsigned char>(input[0])) && (input[0] != '-') && (input[0] != '+')) {
			cout << "\aInvalid leading characters - Please try again." << endl;
			continue;
		} //if

		//convert the string to an integer - stoi() throws if it cannot convert
		try {
			number = stoi(input, &pos);
		} //try
		catch (const invalid_argument&) {
			cout << "\aThat is not a whole number - Please try again." << endl;
			continue;
		} //catch
		catch (const out_of_range&) {
			cout << "\aThat number is too large - Please try again." << endl;
			continue;
		} //catch

		//make sure there are no characters after the integer
		if (pos != input.length()) {
			cout << "\aInvalid trailing characters - Please try again." << endl;
			continue;
		} //if

		validInput = true;	//all validation checks passed

	} while (!validInput);

	return number;	//return only after the user has entered a valid integer
} //getInteger

/*
	Purpose:
		Prompts the user for an integer that must fall within a specified range.

	Parameters:
		prompt   - Prompt displayed to the user.
		minValue - Lowest acceptable value.
		maxValue - Highest acceptable value.

	Returns:
		A validated integer between minValue and maxValue.

	How It Works:
		1. Builds a prompt displaying the valid range.
		2. Calls the basic getInteger() function.
		3. Checks whether the value is outside the range.
		4. Repeats until a valid value is entered.
*/
int getInteger(const string& prompt, const int minValue, const int maxValue)
{
	int number{ 0 };			//stores validated input
	bool needValue{ true };		//controls the validation loop
	string newPrompt{ prompt + " (" + to_string(minValue) + " to " + to_string(maxValue) + "): " };	//prompt showing the range

	do {
		number = getInteger(newPrompt);	//reuse the basic validation function

		needValue = ((number < minValue) || (number > maxValue));	//check the range

		if (needValue) {
			cout << "\aValue must be between " << minValue << " and " << maxValue << " - Please re-enter." << endl;
		} //if

	} while (needValue);

	return number;
} //getInteger

/*
	Purpose:
	Prompts the user for an item name and repeats until the name contains
	only letters. Item names in the purchase records are single words, so
	numbers, spaces and symbols are rejected with a message.

	Parameter:
		prompt - The message displayed to the user requesting input.

	Returns:
		An item name made up of letters only.
*/
string getItemName(const string& prompt)
{
	string input{ "" };			//the item name entered by the user
	bool validInput{ false };	//controls the validation loop

	do {
		cout << prompt;
		input = readLine();	//read the entire line of input

		validInput = true;	//assume the name is valid until a non-letter is found

		//check every character - item names can only contain letters
		for (char letter : input) {
			if (!isalpha(static_cast<unsigned char>(letter))) {
				validInput = false;
				break;	//no need to check the rest of the name
			} //if
		} //for letter

		if (!validInput) {
			cout << "\aItem names can only contain letters (for example Apples) - Please try again." << endl;
		} //if

	} while (!validInput);

	return input;
} //getItemName
