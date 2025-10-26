/*
 * ProjectThree.cpp
 *
 *  Date: October 19, 2025
 *  Author: Arvin Agas
 */

#include <iostream>
#include "CornerGrocer.h"

using namespace std;

int main() {
	// Attempt to run the program
	try {
		// Instantiates new CornerGrocer application
		CornerGrocer cg;

		// Runs the program
		cg.runApp();
	}
	catch (...) { // Handles any exception at the cost of not knowing exact error
		cout << endl << "An error has occured while running the application.";

		// Pause for user acknowledgement
		system("pause");

		return 1; // Program terminated due to exception
	}

	return 0; // Successful execution
}