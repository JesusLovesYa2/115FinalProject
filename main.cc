#pragma 
#include "graph.h"
#include "display.h"
#include "util.h"
#include "algo.h"
#include "char.h"
#include "map.h"
#include "mapToGraph.h"

#include <iostream>
#include <cctype>

using namespace std;

//char checkForOtherCharacter(int x, int y, Character* ch, Display d);//used to prevent character overlap

int main() {
	//trying to snoop on your OS 
	const char* env = getenv("PATH");
	char ub = env[0];//useful bit 
	int TERM = 2;
	if (ub == '\\' || ub == 'C') TERM = 0;//probably Windows 
	else if (ub == '/') TERM = 1;//probably UNIX 

	//TEMPORARY
//#define TESTING
#ifdef TESTING 
	Graph<int> g;
	int one = g.insert(1);
	int two = g.insert(2);
	g.dbl_connect(one, two);
	g.print();

	auto s = system(NULL);
	system("echo system");
	system("ls");

	for (int i = 30; i < 38; i++) {
		for (int j = 40; j < 48; j++) {
			cout << ESC << i << ";" << j << "m#" << RESET << " ";
		}
		cout << endl;
	}

	for (int i = 0; i < 256; i++) {
		if (i % 4 == 0 && i) cout << endl;
		cout << i;
		print_string("^ ", 7, i);
		print_string(". ", 3, i);
		print_string("\" ", 2, i);
		print_string("_ ", 10, i);
		print_string("~ ", 4, i);
		cout << "\t";
	}
	cout << endl;

	ifstream ifs;
	ifs.open("map4.txt", ifstream::in);//In the future maybe open all three maps right away, display them and then let user choose?
	Map m(ifs);//Make the map
	Display d(&m);//Make a display from the map
	d.print();
	d.get_char('G')->get_graph()->print();
#else 
	unsigned int i = ~0;
	i = i >> 1;
	int j = i;
	j++;
	//cout << i << " " << j << endl;

	//Open all files and make maps out of them
	ifstream tif("map1.txt");
	Map tm1(tif);
	tif.close();
	tif.open("map2.txt");
	Map tm2(tif);
	tif.close();
	tif.open("map3.txt");
	Map tm3(tif);
	tif.close();

	//Turn maps into displays so we can output them
	Display d1(&tm1);
	Display d2(&tm2);
	Display d3(&tm3);

	//Print the displays so the user can make an informed choice
	cout << "Map 1:" << endl;
	d1.print();
	cout << "Map 2:" << endl;
	d2.print();
	cout << "Map 3:" << endl;
	d3.print();
	cout << "Enter choice: ";
	int fc;
	cin >> fc;
	//string file = "map" + static_cast<char>(fc + 48) + ".txt";
	string file = "map";
	file += static_cast<char>(fc + 48);//Turns user input into a number with the power of ascii
	file += ".txt";
	ifstream ifs(file);
	if (!ifs.is_open()) die("File could not be opened.");
	Map m(ifs);
	ifs.close();

	Display d(&m);

	bool loop = true;
	while (loop) {//Where the rest of the user experience will take place
		cout << "Waiting for input ('h' for hint): ";
		char cmd;
		//cmd is command (all commands are single-character except coordinates (we make a second cmd later for those) 
		cmd = cin.get();//operator>> doesn't capture whitespace (but we need that) 
		if (cmd == 'h') {
			cout << "\'h\' - display this guide." << endl;
			cout << "\'f\' - display character coordinates." << endl;
			cout << "\' \' or \'c\' - move all characters one step forward." << endl;
			cout << "\'s\' - select a character to move." << endl;
			cout << "\'q\' - quit." << endl;
		}
		else if (cmd == 'q') {
			loop = 0;//exit the loop when it next goes around 
		}
		else if (cmd == 's') {
			cout << "Enter name or coordinates: ";
			cmd = cin.get();
			string cs = "MBFG";//container str for checking against 
			Character* ch = nullptr;
			if (cs.find(cmd) != string::npos) {
				ch = d.get_char(cmd);//get character named cmd 
			}
			else if (isdigit(cmd)) {//from cctype, returns true if '0'<cmd<'9' 
				char cmd2 = cin.get();//eat the separator 
				cmd2 = cin.get();
				ch = d.get_char_at(cmd - 48, cmd2 - 48);//get character at cmd1, cmd2 (- 48 is to convert from char to int) 
			}
			else cout << "Name or coordinates not acceptable." << endl;
			if (ch) {
				cout << "Enter target coordinates: ";
				cmd = cin.get();//nom 
				cmd = cin.get();
				char cmd2 = cin.get();//nom 
				cmd2 = cin.get();
				cout << "cmd=" << cmd - 48 << ", cmd2=" << cmd2 - 48 << endl;
				//if (checkForOtherCharacter(cmd - 48, cmd2 - 48, ch, d) == 'N') {//if no char already at destination
				ch->go_to(cmd - 48, cmd2 - 48);
				//}
				/*else {
					cout << "Tile is already occupied by " << checkForOtherCharacter(cmd - 48, cmd2 - 48, ch, d) << "." << endl;
				}*/
			}
			else cout << "Character not found." << endl;
			ch = nullptr;

		}
		else if (cmd == 'c' || cmd == ' ') {//TODO add checks using checkForOtherCharacter (potential for two characters to meet head on?), maybe make it so only one char at a time can move
			d.step('M');//cleaner to repeat this one function 
			d.step('B');//compared to making Display handle them all 
			d.step('F');
			d.step('G');
			d.reset_paths();
			d.draw('M');
			d.draw('B');
			d.draw('F');
			d.draw('G');
			if (TERM == 1) system("clear");//hopefully has clear 
			else if (TERM == 0) system("cls");//hopefully has cls 
			//if neither, don't attempt to clear the screen 

			d.print();
		}
		else if (cmd == 'd') {
			d.reset_paths();
			d.draw('M');
			d.draw('B');
			d.draw('F');
			d.draw('G');
			if (TERM == 1) system("clear");
			else if (TERM == 0) system("cls");
			d.print();
		}
		else if (cmd == 'f') {
			d.find_chars();
		}
	}
	cout << "Program finished." << endl;//Goodbye 
#endif 
}
//
//s0
//Enter name or coordinates: 0
//Enter target coordinates : 055

char checkForOtherCharacter(int x, int y, Character* ch, Display d) {//Return true means that there is different character on that spot already
	char charName = ch->get_character_name();
	char occupied = 'N';
	if (d.get_char_at(y, x) != nullptr) {//row, col, something is at the destination
		if (charName != d.get_char_at(y, x)->get_character_name()) {
			occupied = d.get_char_at(y, x)->get_character_name();
		}
	}
	return occupied;//Return name of the other char at the location
}
