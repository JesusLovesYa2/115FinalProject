#pragma once

#include "util.h"//For the matrix
#include <fstream>//To read in files
#include <iostream>//Let's us do outputs for tests
#include <string>//Makes it easier to read the file
#include <sstream>

/*
Symbols and meanings for the map
^=mountain, .=desert, "=forest,_=plain, ~=water CHANGING PLAIN FROM SPACE TO UNDERSCORE ( vs_)
*/
class Map {

	Matrix<char>* grid;//I've been doing all this in the web editor, I'll test the code in a bit
	Pair<int,int> posM;
	Pair<int, int> posB;
	Pair<int, int> posF;
	Pair<int, int> posG;

public:
	Map(ifstream& inputFile) {//Make a map from a input file 
		//We have a decision to make, 1.Make the Map grow dynamicly while reading or 2. Make a bigger map than we need and fill it in as we go.
		//inputFile.open("map1.txt", ifstream::in);//TODO MAKE SURE THAT WE SIMPLY TAKE A INPUTFILE HERE INSTEAD OF FORCING IT TO BE MAP 1
		if (!inputFile.is_open()) {
			std::cout << "File did not open, using a default matrix" << std::endl;
			//TODO default matrix here with default value that will signal to read a newline if reached by the mapToGraph function, 
			//I'm thinking '!' is good.
			//Matrix(int nw, int nh, T v, int nm = 100), constructor for reference
			grid = new Matrix<char>(10, 10, '!');// 10 by 10 matrix filled with '!' by default. Default size is 100 but we can make it bigger
			//by adding a fourth value
		}
		std::string s;

		//Read first line to get width and height
		//cout << "Getting 1st line" << endl;
		getline(inputFile, s);
		std::istringstream iss(s);

		int holdWidth=0;
		int holdHeight=0;
		std::string val;
		//Width and height
		getline(iss, val, ' ');
		holdWidth = stoi(val);
		getline(iss, val, ' ');
		holdHeight = stoi(val);
		//CHECK MAP THREE FOR THE NEXT PARTS WE SHOULD READ
		//I propose we have "No space" input, like -1 -1 to signify that a character can't go on the map.

		grid = new Matrix<char>(holdWidth, holdHeight, '!');

		//CHECK MAP THREE FOR THE NEXT PARTS WE SHOULD READ
		//I propose we have "No space" input, like -1 -1 to signify that a character can't go on the map.
		int x;
		int y;
		//Monkey position
		//cout << "Getting 2nd line" << endl;
		getline(inputFile, s);
		std::istringstream issM(s);
		getline(issM, val, ' ');//Extra to get rid of filler character char
		cout << val << endl;
		getline(issM, val, ' ');
		cout << val << endl;
		x = stoi(val);
		getline(issM, val, ' ');
		y = stoi(val);
		posM.x = x;
		posM.y = y;

		//Bird position
		//cout << "Getting 3rd line" << endl;
		getline(inputFile, s);
		std::istringstream issB(s);
		getline(issB, val, ' ');//Extra to get rid of filler character char
		getline(issB, val, ' ');
		x = stoi(val);
		getline(issB, val, ' ');
		y = stoi(val);
		posB.x = x;
		posB.y = y;

		//Fish position
		//cout << "Getting 4th line" << endl;
		getline(inputFile, s);
		std::istringstream issF(s);
		getline(issF, val, ' ');//Extra to get rid of filler character char
		getline(issF, val, ' ');
		x = stoi(val);
		getline(issF, val, ' ');
		y = stoi(val);
		posF.x = x;
		posF.y = y;

		//Frog position
		//cout << "Getting 5th line" << endl;
		getline(inputFile, s);
		std::istringstream issG(s);
		getline(issG, val, ' ');//Extra to get rid of filler character char
		getline(issG, val, ' ');
		x = stoi(val);
		getline(issG, val, ' ');
		y = stoi(val);
		posG.x = x;
		posG.y = y;
		
		//Use these to to put each char in the right spot
		int xIndex = 0;
		int yIndex = 0;

		while (getline(inputFile, s)) {//Read from file into s one line at a time until it can't
			for (char c : s) {//Range based for loop that goes until s is done
				grid->set(xIndex, yIndex, c);
				xIndex++;//Move to the right
			}
			xIndex = 0;//Back to the first column
			yIndex++;//Move down one row
		}
	}

	~Map() {
		delete grid;
	}

	int get_height() const {
		return grid->get_height();
	}

	int get_width() const {
		return grid->get_width();
	}

	char get(int x, int y) const {//Return value at x, y
		return grid->get(x, y);
	}

	bool set(int x, int y, char c) {//Set value at x, y
		return grid->set(x, y, c);
	}

	void print(bool n = false) {//Print all the values, the bool n changes the layout for printing and the results
		grid->print(n);			//(It looks to me that n true relies on individual arrays and n false just uses the matrix)
	}

	bool pop_c(int c) {
		//remove a column without moving others 
		return grid->pop_c(c);
	}
	bool pop_r(int r) {
		//remove a row without moving others 
		return grid->pop_r(r);
	}

	//Both find an empty row/column and fill in default values or make a new row/column if there is no empty space
	int add_c() {
		return grid->add_c();
	}
	int add_r() {
		return grid->add_r();
	}

	Pair<int, int> getStart(char c) {
		if (c == 'M') {
			cout << "posM:" << posM.x << "," << posM.y << endl;
			return posM;
		}else if (c == 'B') {
			cout << "posB:" << posB.x << "," << posB.y << endl;
			return posB;
		}
		else if(c == 'F') {
			cout << "posF:" << posF.x << "," << posF.y << endl;
			return posF;
		}
		else if(c == 'G') {
			cout << "posG:" << posG.x << "," << posG.y << endl;
			return posG;
		}
		else {
			cout << "invalid" << endl;
			Pair<int, int> invalid;
			invalid.x, invalid.y = -1;
			return invalid;
		}
	}
};

