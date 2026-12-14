/*
* Nir Ben Ami
* Project Three - Corner Grocer
* GroceryTracker.h
* Purpose: Definition of the GroceryTracker class. The class reads the
* Corner Grocer's daily purchase records, counts how many times each item
* was purchased, backs the counts up to frequency.dat and displays the
* counts as a list or as a histogram.
*/
#ifndef CORNER_GROCER_GROCERY_TRACKER_H_
#define CORNER_GROCER_GROCERY_TRACKER_H_

#include <map>
#include <string>

using namespace std;

class GroceryTracker
{
public:
	GroceryTracker() = default;	//default constructor - members are initialized below

	//reads the input file and creates the frequency.dat backup - throws runtime_error if a file cannot be used
	void Initialize();

	//returns how many times an item was purchased (0 if the item was not purchased)
	int GetItemFrequency(const string& itemName) const;

	//display methods - const because they only read the counts
	void PrintFrequencies() const;	//menu option 2 - every item with its count
	void PrintHistogram() const;		//menu option 3 - every item with one symbol per purchase

	//helper methods
	string centerText(const string& text, int length, char fill = ' ') const;
	void printChar(int times, char charToPrint = ' ') const;

private:
	/*
	* Private members use Pascal case to identify they are private
	*/
	const string INPUT_FILE_NAME{ "CS210_Project_Three_Input_File.txt" };	//daily purchase records from the store
	const string BACKUP_FILE_NAME{ "frequency.dat" };						//backup of the item counts
	static constexpr char HISTOGRAM_SYMBOL{ '*' };	//symbol printed once for each purchase
	static constexpr int ITEM_WIDTH{ 14 };			//width of the item name column
	static constexpr int COUNT_WIDTH{ 6 };			//width of the count column
	static constexpr int REPORT_WIDTH{ 40 };		//width of the report titles and lines

	map<string, int> ItemFrequencies;	//key = item name, value = number of times the item was purchased

	//private methods use Pascal case
	void LoadItems();										//reads the input file and counts each item
	void SaveBackup() const;								//writes every item and its count to frequency.dat
	string ToLowerCase(const string& text) const;			//returns a lower case copy of text for comparisons
	void PrintTitle(const string& title) const;				//prints a centered report title between two lines

}; //class GroceryTracker

#endif // CORNER_GROCER_GROCERY_TRACKER_H_
