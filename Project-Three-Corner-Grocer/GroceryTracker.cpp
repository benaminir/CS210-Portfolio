/*
* Nir Ben Ami
* Project Three - Corner Grocer
* GroceryTracker.cpp
* Purpose: Method definitions for the GroceryTracker class. Reads the
* purchase records into a map, backs the counts up to frequency.dat and
* displays the item frequencies as a list or as a histogram.
*/
#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <string>
#include <cctype>
#include "GroceryTracker.h"

using namespace std;

/*
* Public methods
*/

void GroceryTracker::Initialize()
{
	/*
	* This function prepares the tracker when the program starts.
	* It reads the purchase records and then creates the frequency.dat
	* backup without any user intervention, as the requirements ask.
	*/
	LoadItems();	//count every item in the input file
	SaveBackup();	//back up the counts to frequency.dat
} //Initialize

int GroceryTracker::GetItemFrequency(const string& itemName) const
{
	/*
	* This function returns how many times an item was purchased.
	* The search ignores upper and lower case, so "apples", "APPLES" and
	* "Apples" all find the same item. Returns 0 if the item was not purchased.
	*/
	string searchName{ ToLowerCase(itemName) };	//lower case copy of the name the user entered
	int frequency{ 0 };							//count found for the item (stays 0 if not found)

	//compare the user's item to each item in the map, ignoring case
	for (const auto& item : this->ItemFrequencies) {
		if (ToLowerCase(item.first) == searchName) {
			frequency = item.second;	//item.second is the number of purchases
			break;						//item names are unique, so stop searching
		} //if
	} //for item

	return frequency;
} //GetItemFrequency

void GroceryTracker::PrintFrequencies() const
{
	/*
	* This function prints every item paired with the number of times it was
	* purchased, followed by the total number of purchases.
	* The map keeps the items in alphabetical order.
	*/
	int totalPurchases{ 0 };	//sum of all item counts

	PrintTitle("Item Frequencies");

	//one line per item: name left aligned, count right aligned
	for (const auto& item : this->ItemFrequencies) {
		cout << left << setw(ITEM_WIDTH) << item.first
			<< right << setw(COUNT_WIDTH) << item.second << endl;
		totalPurchases += item.second;	//add this item to the total
	} //for item

	printChar(REPORT_WIDTH, '-');
	cout << left << setw(ITEM_WIDTH) << "Total"
		<< right << setw(COUNT_WIDTH) << totalPurchases << endl;
	cout << endl;	//blank line before the menu returns
} //PrintFrequencies

void GroceryTracker::PrintHistogram() const
{
	/*
	* This function prints every item followed by one symbol for each time
	* the item was purchased, so the length of each bar matches its count.
	*/
	PrintTitle("Item Purchase Histogram");

	//one bar per item - string(count, symbol) builds the bar without a loop
	for (const auto& item : this->ItemFrequencies) {
		cout << left << setw(ITEM_WIDTH) << item.first
			<< string(item.second, HISTOGRAM_SYMBOL) << endl;
	} //for item

	cout << right << endl;	//restore the default alignment and add a blank line
} //PrintHistogram

/*
* Private methods
*/

void GroceryTracker::LoadItems()
{
	/*
	* This function opens the input file and reads it one item at a time.
	* Each item is used as a key in the map and its count is increased by 1.
	* If the item is not in the map yet, the map adds it with a count of 0 first.
	* Throws runtime_error if the file cannot be opened or contains no items.
	*/
	ifstream inputFile;		//stream used to read the purchase records
	string itemName{ "" };	//item read from the current line

	inputFile.open(INPUT_FILE_NAME);

	//stop the program with a clear message if the file is missing
	if (!inputFile.is_open()) {
		throw runtime_error("Could not open " + INPUT_FILE_NAME + ". Make sure it is in the project folder.");
	} //if

	//>> skips blank lines and extra spaces, so only item names are counted
	while (inputFile >> itemName) {
		++this->ItemFrequencies[itemName];	//add one purchase for this item
	} //while

	inputFile.close();

	//an empty file would leave nothing to report
	if (this->ItemFrequencies.empty()) {
		throw runtime_error(INPUT_FILE_NAME + " does not contain any items.");
	} //if
} //LoadItems

void GroceryTracker::SaveBackup() const
{
	/*
	* This function writes every item and its count to frequency.dat,
	* one item per line, for example "Apples 4".
	* Throws runtime_error if the backup file cannot be created.
	*/
	ofstream backupFile;	//stream used to write the backup

	backupFile.open(BACKUP_FILE_NAME);

	if (!backupFile.is_open()) {
		throw runtime_error("Could not create " + BACKUP_FILE_NAME + ".");
	} //if

	//write each item name, a space and its count
	for (const auto& item : this->ItemFrequencies) {
		backupFile << item.first << " " << item.second << endl;
	} //for item

	backupFile.close();
} //SaveBackup

string GroceryTracker::ToLowerCase(const string& text) const
{
	/*
	* This function returns a lower case copy of text so item names can be
	* compared without worrying about upper and lower case.
	*/
	string lowerText{ text };	//copy of text that will be changed to lower case

	for (char& letter : lowerText) {
		letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));	//change each letter
	} //for letter

	return lowerText;
} //ToLowerCase

void GroceryTracker::PrintTitle(const string& title) const
{
	/*
	* This function prints a report title centered between two lines.
	*/
	cout << endl;
	printChar(REPORT_WIDTH, '=');
	cout << centerText(title, REPORT_WIDTH) << endl;
	printChar(REPORT_WIDTH, '=');
} //PrintTitle

/*
* Helper methods
*/

string GroceryTracker::centerText(const string& text, int length, char fill) const
{
	/*
	* text the text to center
	* length the length of the line to center the text.
	* Note the line must be > text length to be able to center otherwise returns the original text unchanged
	* function will use a space if no fill character is passed
	*/
	int textLength{ static_cast<int>(text.length()) };	//get the length of the text to be centered
	string centeredText{ "" };							//stores final version of text with padding

	//if the text is same or longer than the line length, return the original text
	if (textLength >= length) {
		return text;
	} //if

	int charsNeeded{ length - textLength };		//how many characters are needed to fill on left and right
	int paddingNeeded{ charsNeeded / 2 };		//calculate the number of padding characters needed
	string padding(paddingNeeded, fill);		//padding used on each side

	centeredText = (padding + text + padding);

	if ((charsNeeded % 2) != 0) {	//odd number needed - add one more so the line is the full length
		centeredText.insert(0, 1, fill);
	} //if

	return centeredText;
} //centerText

void GroceryTracker::printChar(int times, char charToPrint) const
{
	/*
	* This function will print a passed character times, followed by a new line.
	* If no character is passed the charToPrint will be a space (' ').
	*/
	string line(times, charToPrint);	//use this instead of a for loop
	cout << line << endl;
} //printChar
