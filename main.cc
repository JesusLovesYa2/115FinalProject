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


int main() {
#ifdef TESTING 
	Graph<int> g;
	int one = g.insert(1);
	int two = g.insert(2);
	g.dbl_connect(one,two);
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
	ifs.open("map1.txt", ifstream::in);//In the future maybe open all three maps right away, display them and then let user choose?
	Map m(ifs);
	Display d(&m);
	d.print();
#else 
	cout << "Enter file to read map from: ";
	string file;
	cin >> file;
	/*cout << "Enter character name (pick from M, B, F, and G): ";
	char cn;
	cin >> cn;
	cout << "Enter character start coordinates (row col): ";
	int sr, sc;
	cin >> sr >> sc;*/
	//NOTE - might do this still, but probably not 
	//easier to include preset start positions for each character 
	//so they definitely start on a valid tile 
	
	/*string testStr = "MBFG";
	if (testStr.find(cn) == string::npos) die("Not a valid character name.");*/
	//see NOTE above 
	ifstream ifs(file);
	if (!ifs.is_open()) die("File could not be opened.");
	Map m(ifs);
	ifs.close();
	/*bool bb = (sr < 0) || (sc < 0);
	bb = bb || (sr >= m.get_height()) || (sc >= m.get_width());
	if (bb) die("Start position out of bounds.");*/
	//see NOTE above 
	
	
	Display d(&m);
	//todo - finish setting up? 

	bool loop = true;
	while (loop) {
		cout << "Waiting for input ('h' for hint): ";
		char cmd;//command (all commands are single-character except coordinates (we make a second cmd later for those) 
		cmd = cin.get();//operator>> doesn't capture whitespace (but we need that) 
		if (cmd == 'h') {
			cout << "\'h\' - display this guide." << endl;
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
				cmd = cin.get();
				cmd2 = cin.get();//nom 
				cmd2 = cin.get();
				ch->go_to(cmd - 48, cmd2 - 48);
			}
			else cout << "Character not found." << endl;
			Character* ch = nullptr;

		}
		else if (cmd == 'c' || cmd == ' ') {
			d.step('M');//cleaner to repeat this one function 
			d.step('B');//compared to making Display handle them all 
			d.step('F');
			d.step('G');
		}
	}
	cout << "Program finished." << endl;//Goodbye 
#endif 
}



