#ifndef H_DISPLAY 
#define H_DISPLAY 

#pragma once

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
	Array<bool>* pa;
	//int sr;//screen rows 
	//int sc;//screen columns 
	int r;//needed rows (from Map) 
	int c;//needed columns (from Map) 

	public:
	Display(Map* mp);
	~Display();

	void reset_paths();

	void draw(char n);

	void print();

	string bg_color(int c);
	//idr what these were for 
	string fg_color(int c);
	//given a display character, return its color code  

	Character* get_char(char n);
	//get the Character named n 
	Character* get_char_at(int row, int col);
	//get a Character at (r,c) (if there is one) 

	void step(char n);
	//move n one step forward 

	void find_chars();
	//reveal positions of the chars 
};


#endif 


