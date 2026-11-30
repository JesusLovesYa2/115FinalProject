#include "graph.h"
#include "display.h"
#include "util.h"
#include "algo.h"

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
	cout << "Enter character name (pick from M, B, F, and G): ";
	char cn;
	cin >> cn;
	cout << "Enter character start coordinates (row col): ";
	int sr, sc;
	cin >> sr >> sc;
	
	//TODO - check all inputs for validity 

	ifstream ifs(file);
	Map m(ifs);
	
	Graph<char>* mg = nullptr;//TODO - properly initialize these 
	Graph<char>* bg = nullptr;
	Graph<char>* fg = nullptr;
	Graph<char>* gg = nullptr;
	
	mapToGraph(m, 'M', mg);
	mapToGraph(m, 'B', bg);
	mapToGraph(m, 'F', fg);
	mapToGraph(m, 'G', gg);
#endif 
}



