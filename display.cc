#include "display.h"

using namespace std;

Display::Display(Map* mp) {
	//initialize a Display for the given Map 
	m = mp;
	r = m->get_height();
	c = m->get_width();
	//cout << "First map printing(display.cc)" << endl;
	//m->print();//See if there is a noticeable change
	M = new Character('M',m);//Right now M works but B doesn't
	//cout << "Second map printing(display.cc)" << endl;
	//m->print();//FAILS HERE, WE CAN'T USE SAME MAP TWICE
	B = new Character('B',m);
	F = new Character('F',m);
	G = new Character('G',m);
	pa = new Array<bool>(r * c, 0);
}

Display::~Display() {
	//delete m;//this probably won't cause problems, right? Right? 
	m = nullptr;
	delete M;
	delete B;
	delete F;
	delete G;
	delete pa;
}

void Display::reset_paths() {
	pa->iota(r*c,0,0);
}

void Display::draw(char n) {
	Character* ch = get_char(n);
	Graph<char>* p = ch->get_path();
	if (p) {
		Pair<int,int> pos = ch->get_pos();
		int pn = pos.x * c + pos.y;
		Array<Pair<int,char>>* a = p->get_adjacent(pn);
			
		while (a->get_size()) {
			pa->place(1,pn);
			pn = a->get(0).x;
			delete a;
			a = p->get_adjacent(pn);
		}
		delete a;
		pa->place(1,pn);
	}
	ch = nullptr;
	p = nullptr;
}

void Display::print() {
	//print this Display's Map and Characters 
	//system("clear");//runs clear in the terminal 
	//				to keep the map's screen position consistent 

	/*draw('M');
	draw('B');
	draw('F');
	draw('G');*/

	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			char ch = m->get(j,i);
			string s;
			s += ch;
			s += " ";

			//check that this tile isn't under a Character 
			//if it is, amend the output string 
			Pair<int,int> ttp(i,j);//this tile's position 
			Pair<int,int> cmp = M->get_pos();//a character's position 
			if (ttp == cmp) s.at(0) = 'M';
			cmp = B->get_pos();
			if (ttp == cmp) s.at(0) = 'B';
			cmp = F->get_pos();
			if (ttp == cmp) s.at(0) = 'F';
			cmp = G->get_pos();
			if (ttp == cmp) s.at(0) = 'G';
			
			//decide colors 
			int fg = get_fg_color(ch);//terrain coloring 
			int bg = (pa->get(i*c+j) ? 52 : 0);//darkred if path, else black 
			
			//write output character 
			print_string(s,fg,bg);
		}
		cout << endl;
	}
	cout << endl;
}

void print_string(string s, int fg, int bg) {
	//terminal magic 
	//I think the m in there is the termination for the color codes 
	//38/48 signal expanded color palettes for fg/bg, respectively
	//the 5s signal an 8-bit color palette (0-255) 
	cout << ESC << "38;5;" << fg << ";48;5;" << bg << "m" << s << RESET;
}

int get_fg_color(char c) {
	//given a display character, return its color code 
	int r = 39;//default color 
	if (c == '^') r = 7;//white 
	else if (c == '.') r = 3;//yellow 
	else if (c == '\"') r = 2;//green 
	else if (c == '_') r = 10;//lightgreen 
	else if (c == '~') r = 4;//blue 
	else {
		Array<char> a(4,0);//I got tired of writing conditionals 
		a.push_back('M');//so this is better, or at least different 
		a.push_back('B');//this actually isn't being used 
		a.push_back('F');//because c is always the terrain anyway 
		a.push_back('G');//which maybe isn't good? We'll see, ig 
		if (a.find(c) != -1) r = 1;//red 
	}
	return r;
}

Character* Display::get_char(char n) {
	//return a Character* corresponding to the given name n 
	Character* r = nullptr;
	if (n == 'M') r = M;
	else if (n == 'B') r = B;
	else if (n == 'F') r = F;
	else if (n == 'G') r = G;
	return r;
}

Character* Display::get_char_at(int row, int col) {
	//Tells you what character is at row and col
	Character* r = nullptr;
	if (M->get_pos().x == row && M->get_pos().y == col) r = M;
	else if (B->get_pos().x == row && B->get_pos().y == col) r = B;
	else if (F->get_pos().x == row && F->get_pos().y == col) r = F;
	else if (G->get_pos().x == row && G->get_pos().y == col) r = G;
	return r;
}

void Display::step(char n) {
	//move n one step along its path 
	Character* ch = get_char(n);
	if (!n) die("Unexpected bad input for step()");//should never run 
	Pair<int,int> pos = ch->get_pos();//Current position
	Pair<int,int> tar = ch->get_tar();//Target position
	Graph<char>* p = ch->get_path();
	if (pos == tar) {//The character is already at the destination
		delete p;
		ch->set_path(nullptr);
	}
	else {
		if (pos.x >= 0 && pos.y >= 0 && p) {//Ensure character is in the map (or at least not negative) and that we have a path to follow
			int opos = pos.x * m->get_width() + pos.y;//pos is in r,c, not x,y 
			Array<Pair<int,char>>* a = p->get_adjacent(opos);//Get path as an array of pairs (x,y)
			int npos = a->get(0).x;//Next position
			if (!get_char_at(npos / m->get_width(), npos % m->get_width())) {//Check for character in space we are moving to
				p->remove(opos);
				ch->set_pos(npos / m->get_width(), npos % m->get_width());
			}
			delete a;
		}
		p = nullptr;
	}
	ch = nullptr;//don't delete it yet 
}

void Display::find_chars() {
	//print the positions of every Character in the Display 
	cout << "M: ";
	M->get_pos().print();
	cout << "B: ";
	B->get_pos().print();
	cout << "F: ";
	F->get_pos().print();
	cout << "G: ";
	G->get_pos().print();
}


