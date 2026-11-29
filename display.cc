#include "display.h"

using namespace std;

Display::Display(Map* mp) {
	m = mp;
	r = m->get_height();
	c = m->get_width();
	int tr = system("tput lines");
	int tc = system("tput cols");
	cout << tr << " " << tc << endl;
}

Display::~Display() {
	delete m;
}

//Didn't end up using Color, will probably delete later 
std::ostream& operator<<(std::ostream& os, Color& c) {
	os << c.r << ";" << c.g << ";" << c.b;
	return os;
}

void Display::print() {
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			char ch = m->get(j,i);
			string s;
			s += ch;
			s += " ";
			
			//TODO - how to store which tiles are path tiles? 
			bool path = false;
			
			//decide colors 
			int fg = get_fg_color(ch);
			int bg = (path ? 52 : 0);
			
			//write output character 
			print_string(s,fg,bg);
		}
		cout << endl;
	}
	cout << endl;
	//TODO - move this line to whatever function handles the UI 
	cout << "Enter character name or coordinates to select, or enter \' \' or \'c\' to continue: ";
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



