/*
 * CornerGrocer.cpp
 *
 *  Date: October 19, 2025
 *  Author: Arvin Agas
 */

#include "CornerGrocer.h"

// Default constructor
CornerGrocer::CornerGrocer() {
	m_isRunning = true;
	readTxtFile();
	writeDatFile();
}

// Reads from given txt file and populates map
void CornerGrocer::readTxtFile() {
	ifstream inFS;
	string itemName;

	inFS.open("CS210_Project_Three_Input_File.txt");

	// Check to see if file could be opened
	if (!inFS.is_open()) {
		cout << "Could not open CS210_Project_Three_Input_File.txt" << endl;
	}

	while (inFS >> itemName) {
		// Update key if entry already exists
		if (m_itemHistoryMap.count(itemName)) {
			m_itemHistoryMap[itemName] += 1;
		}
		else { // Otherwise create new key:value pair
			m_itemHistoryMap.emplace(itemName, 1);
		}
	}

	// Close file
	inFS.close();
}

// Writes mapped items to dat file
void CornerGrocer::writeDatFile() {
	ofstream outFS;

	outFS.open("frequency.dat");

	// Check to see if file could be opened
	if (!outFS.is_open()) {
		cout << "Could not open frequency.dat" << endl;
	}

	// Iterate over map and output to dat file
	for (const auto& pair : m_itemHistoryMap) {
		outFS << pair.first << " " << pair.second << endl;
	}

	// Close file
	outFS.close();
}

// Entry point via main to run the program
void CornerGrocer::runApp() {
	while (m_isRunning) {
		printMenu();
	}
}

// Prints the menu of choices the user can choose from
void CornerGrocer::printMenu() {
	// Clear screen
	system("cls");

	cout << setfill('=') << setw(65) << "" << endl;
	cout << "[1] Search for specific item" << endl;
	cout << "[2] Display all items with numeric purchase frequency" << endl;
	cout << "[3] Display all items with histogram purchase frequency" << endl;
	cout << "[4] Exit application" << endl;
	cout << setfill('=') << setw(65) << "" << endl;

	menuChoice();
}

// Retrieves and validates user choice
void CornerGrocer::menuChoice() {
	// Allows cin to throw ios_base exceptions for wrong type of inputs
	cin.exceptions(ios_base::failbit | ios_base::badbit);

	int userInput;

	cout << "What would you like to do: ";
	try {
		cin >> userInput; // Throws exception if wrong type of input

		switch (userInput) {
			case 1: // Calls user search
				searchItem();
				break;
			case 2: // Calls numeric display
				displayItemsNumerically();
				break;
			case 3: // Calls histogram display
				displayItemsHistogram();
				break;
			case 4: // Ends program
				endApp();
				break;
			default:
				throw out_of_range("Invalid range. Please enter a number between 1 and 4.");
				break;
		}
	}
	catch (const ios_base::failure& e) { // Catches invalid inputs (strings, doubles)
		cerr << endl << "Invalid input. Please enter a number between 1 and 4." << endl;

		// Clear input stream
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	catch (const out_of_range& e) { // Catches valid inputs outside of 1 and 4
		cerr << endl << e.what() << endl;

		// Clear input stream
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	cout << endl;

	if (m_isRunning) {
		// Pause for user acknowledgement
		system("pause");
	}
}

// Takes input from user and outputs the purchase frequency
void CornerGrocer::searchItem() {
	string userInput;
	string modifiedInput;
	bool isValid;

	isValid = false;

	// Validate input
	while (!isValid) {
		cout << endl << "What item are you searching for: ";
		cin >> userInput;

		try {
			for (char c : userInput) {
				if (!isalpha(c)) {
					throw invalid_argument("The input is invalid. Please try again.");
				}
			}

			isValid = true;
		}
		catch (const invalid_argument& e) {
			cerr << endl << e.what() << endl;

			// Clear input stream
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	// Capitalize first letter, lowercase the rest
	for (int i = 0; i < userInput.size(); i++) {
		if (i == 0) {
			modifiedInput += toupper(userInput.at(i));
		}
		else {
			modifiedInput += tolower(userInput.at(i));
		}
	}


	if (m_itemHistoryMap.count(modifiedInput)) {
		cout << endl << "There have been " << m_itemHistoryMap[modifiedInput] << " purchase(s) of " << modifiedInput << endl;
	}
	else {
		cout << endl << "There have been no purchases of " << modifiedInput << endl;
	}
}

// Outputs grocery items by numbers
void CornerGrocer::displayItemsNumerically() {
	// Draw header
	cout << endl << setfill(' ') << left << setw(15) << "Item" << right << setw(6) << "Amount" << endl;
	cout << setfill('-') << setw(21) << "" << endl;

	// Iterate over map and display "name amount"
	for (const auto& pair : m_itemHistoryMap) {
		cout << setfill('.') << left << setw(15) << pair.first << right << setw(6) << pair.second << endl;
	}
}

// Outputs grocery items by histogram
void CornerGrocer::displayItemsHistogram() {
	// Draw header
	cout << endl << setfill(' ') << left << setw(15) << "Item" << setw(6) << "Amount" << endl;
	cout << setfill('-') << setw(21) << "" << endl;

	// Iterate over map and display "name amount"
	for (const auto& pair : m_itemHistoryMap) {
		cout << setfill(' ') << left << setw(15) << pair.first << setfill('*') << setw(pair.second) << "" << endl;
	}
}

// Sets boolean to false which would end the app
void CornerGrocer::endApp() {
	cout << endl << "Goodbye!";

	m_isRunning = false;
}
