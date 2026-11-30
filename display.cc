#include "display.h"

using namespace std;

Display::Display(Map* mp) {
	m = mp;
	r = m->get_height();
	c = m->get_width();
}

Display::~Display() {
	delete m;
}

void Display::print() {
	system("clear");
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			char ch = m->get(j,i);
			string s;
			s += ch;
			s += " ";
			
			//testing whether current tile is on a path 
			bool path = false;
			Graph<char>* mp = M->get_path();
			Graph<char>* bp = B->get_path();
			Graph<char>* fp = F->get_path();
			Graph<char>* gp = G->get_path();

			//to test, just find this tile in path graphs 
			//if it has neighbors, it is part of the path 
			Array<Pair<int,char>>* r = mp->get_adjacent(i*c+j);
			if (r->get_size()) path = 1;
			delete r;
			r = bp->get_adjacent(i*c+j);
			if (r->get_size()) path = 1;
			delete r;
			r = fp->get_adjacent(i*c+j);
			if (r->get_size()) path = 1;
			delete r;
			r = gp->get_adjacent(i*c+j);
			if (r->get_size()) path = 1;
			delete r;

			mp = nullptr;//these are deleted when going out of scope 
			bp = nullptr;//but they came from Character 
			fp = nullptr;//we still need them there 
			gp = nullptr;//so null them before they go 
			
			//decide colors 
			int fg = get_fg_color(ch);//terrain coloring 
			int bg = (path ? 52 : 0);//darkred if path, else black 
			
			//write output character 
			print_string(s,fg,bg);
		}
		cout << endl;
	}
	cout << endl;
}

void Display::put_char(char n, int nr, int nc) {
	//place a character named n on the map at r,c 
	//TODO - probably not needed anymore? 
	//I'll leave it for now, though 
}

void print_string(string s, int fg, int bg) {
	cout << ESC << "38;5;" << fg << ";48;5;" << bg << "m" << s << RESET;
}

int get_fg_color(char c) {
	int r = 39;
	if (c == '^') r = 7;
	else if (c == '.') r = 3;
	else if (c == '\"') r = 2;
	else if (c == '_') r = 10;
	else if (c == '~') r = 4;
	else {
		Array<char> a(4,0);
		a.push_back('M');
		a.push_back('B');
		a.push_back('F');
		a.push_back('G');
		if (a.find(c) != -1) r = 1;
	}
	return r;
}



