#ifndef H_DISPLAY 
#define H_DISPLAY 

#include "graph.h"
#include "map.h"
#include "char.h"

#include <iostream>
#include <string>

//Definitions 
#define ESC "\033[" 
#define RESET "\033[m" 

void print_string(string s, int fg, int bg);
int get_fg_color(char c);

class Display {
	Map* m;
	Character* M;
	Character* B;
	Character* F;
	Character* G;
	int sr;//screen rows 
	int sc;//screen columns 
	int r;//needed rows (from Map) 
	int c;//needed columns (from Map) 
	//Pair<int,int> mp, bp, fp, gp;//moved to Character 

	public:
	//Display();
	Display(Map* mp);
	~Display();

	void print();

	string bg_color(int c);
	string fg_color(int c);

	void put_char(char n, int nr, int nc);
};


#endif 


