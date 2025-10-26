/*
 * CornerGrocer.h
 *
 *  Date: October 19, 2025
 *  Author: Arvin Agas
 */

#pragma once
#ifndef CORNERGROCER_H_
#define CORNERGROCER_H_

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <fstream>
#include <map>

using namespace std;

class CornerGrocer {
	public:
		CornerGrocer();
		void runApp();
		void printMenu();
		void menuChoice();
		void searchItem();
		void displayItemsNumerically();
		void displayItemsHistogram();
		void endApp();

	private:
		bool m_isRunning;
		map<string, int> m_itemHistoryMap;
		void readTxtFile();
		void writeDatFile();
};

#endif