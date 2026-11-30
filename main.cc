#include "graph.h"
#include "display.h"
#include "util.h"
#include "algo.h"
#include "char.h"

#include <iostream>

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
	
	Character M('M', &m);
	Character B('B', &m);
	Character F('F', &m);
	Character G('G', &m);

	Display d(&m);
	//todo - finish setting up? 

	bool loop = true;
	while (loop) {
		cout << "Waiting for input ('h' for hint): ";
		char cmd;
		cmd = cin.get();//operator>> doesn't capture whitespace 
		if (cmd == 'h') {
			cout << "\'h\' - display this guide." << endl;
			cout << "\' \' or \'c\' - move all characters one step forward." << endl;
			cout << "\'s\' - select a character to move." << endl;
			cout << "\'q\' - quit." << endl;
		}
		else if (cmd == 'q') {
			loop = 0;
		}
		else if (cmd == 's') {
			//TODO - select character 
			//TODO - draw a path 
		}
		else if (cmd == 'c' || cmd == ' ') {
			//TODO - move characters along paths 
		}
	}
	//TODO - end program 
	//
#endif 
}



