#include "display.h"

using namespace std;

Display::Display(Map* mp) {
	//initialize a Display for the given Map 
	m = mp;
	r = m->get_height();
	c = m->get_width();
	M = new Character('M',m);
	B = new Character('B',m);
	F = new Character('F',m);
	G = new Character('G',m);
	pa = new Array<bool>(r * c, 0);
}

Display::~Display() {
	delete m;//this probably won't cause problems, right? Right? 
}

void Display::draw(char n) {
	Character* ch = get_char(n);
	Graph<char>* p = ch->get_path();
	Pair<int,int> pos = ch->get_pos();
	int pn = pos.x * c + pos.y;
	Array<Pair<int,char>>* a = p->get_adjacent(pn);

	while (a->get_size()) {
		pa->place(pn,1);
		pn = a->get(0).x;
		delete a;
		a = p->get_adjacent(pn);
	}
}

void Display::print() {
	//print this Display's Map and Characters 
	system("clear");//runs clear in the terminal 
	//				to keep the map's screen position consistent 

	pa->iota(r*c,0,0);
	draw('M');
	draw('B');
	draw('F');
	draw('G');

	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			char ch = m->get(j,i);
			string s;
			s += ch;
			s += " ";

			//check that this tile isn't under a Character 
			//if it is, amend the output string 
			Pair<int,int> ttp(j,i);//this tile's position 
			Pair<int,int> cmp = M->get_pos();//a character's position 
			if (ttp == cmp) s.at(0) = 'M';
			cmp = B->get_pos();
			if (ttp == cmp) s.at(0) = 'B';
			cmp = F->get_pos();
			if (ttp == cmp) s.at(0) = 'F';
			cmp = G->get_pos();
			if (ttp == cmp) s.at(0) = 'G';
			
			//testing whether current tile is on a path 
			bool path = false;
			Graph<char>* mp = M->get_path();
			Graph<char>* bp = B->get_path();
			Graph<char>* fp = F->get_path();
			Graph<char>* gp = G->get_path();

			//to test, just find this tile in path graphs 
			//if it has neighbors, it is part of the path 
			//TODO - not how these graphs work, need another way 
			Array<Pair<int,char>>* re = mp->get_adjacent(i*c+j);
			if (re->get_size()) path = 1;
			delete re;
			re = bp->get_adjacent(i*c+j);
			if (re->get_size()) path = 1;
			delete re;
			re = fp->get_adjacent(i*c+j);
			if (re->get_size()) path = 1;
			delete re;
			re = gp->get_adjacent(i*c+j);
			if (re->get_size()) path = 1;
			delete re;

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

void Display::step(char n) {
	//move n one step along its path 
	Character* ch = get_char(n);
	if (!n) die("Unexpected bad input for step()");//should never run 
	Pair<int,int> pos = ch->get_pos();
	Graph<char>* p = ch->get_path();
	if (pos.x >= 0 && pos.y >= 0 && p) {
		int opos = pos.x * m->get_width() + pos.y;//pos is in r,c, not x,y 
		int npos = p->get_adjacent(opos)->get(0).x;
		p->remove(opos);
		ch->set_pos(npos / m->get_width(), npos % m->get_width());
	}
	ch = nullptr;//don't delete it yet 
	p = nullptr;//same as above 
}


