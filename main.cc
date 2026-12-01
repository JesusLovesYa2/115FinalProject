#include "graph.h"
#include "display.h"
#include "util.h"
#include "algo.h"
#include "map.h"
#include "mapToGraph.h"

#include <iostream>

using namespace std;


int main() {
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
	cout << "before map" << endl;
	Map m(ifs);
	cout << "after map" << endl;
	cout << "before display" << endl;
	Display d(&m);
	cout << "after display" << endl;
	cout << "before display print" << endl;
	d.print();
	cout << "after display print" << endl;
	//mapToGraph(Map m, char character, Graph * g)
	//Make a graph for each character
	Graph<char> monkeyG;//M
	Graph<char> BirdG;//B
	Graph<char> FishG;//F
	Graph<char> FrogG;//G
	cout << "before mapToGraph" << endl;
	mapToGraph(m, 'M', &monkeyG);
	cout << "after mapToGraph" << endl;
}



