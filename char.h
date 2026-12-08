#pragma once
#ifndef H_CHAR 
#define H_CHAR 

#include "map.h"
#include "mapToGraph.h"
#include "algo.h"

using namespace std;

class Character {
	Pair<int,int> pos;//position, in (r,c) 
	Pair<int,int> tar;//target, in (r,c) 
	Graph<char>* g;//full graph, w/ weights tailored to this Character 
	Graph<char>* p;//path from dijkstraSS 
	Map* m;//the map shared between 4 Characters and the Display 
	char c;//this Character's name 
	GraphAlgo<char>* ga;

	public:
	Character(char nc, Map* nm) {
		c = nc;
		m = nm;
		g = new Graph<char>;
		mapToGraph(m,c,g);
		pos = m->getStart(c);
		p = nullptr;
		ga = new GraphAlgo<char>(g);
	}
	~Character() {
		delete g;
		delete p;
		delete ga;
		//delete m;
		m = nullptr;
	}

	char get_character_name() const {
		return c;
	}

	Pair<int,int> get_pos() const {
		return pos;
	}
	void set_pos(int r, int c) {
		pos.x = r;
		pos.y = c;
	}

	Pair<int,int> get_tar() const {
		return tar;
	}

	Graph<char>* get_graph() {
		return g;
	}

	Graph<char>* get_path() {
		return p;
	}
	void set_path(Graph<char>* np) {
		p = np;
	}

	void go_to(int row, int col) {
		cout << "char.h" << endl;
		if (p) delete p;//If we are already on a path, delete the old one
		tar.x = row;
		tar.y = col;
		p = ga->dijkstraSS(row * m->get_width() + col);//Get the path using the target
		if (!p) die("Unexpected nullptr");
		if (!p->count_edges()) die("Empty path Graph");
	}
};

#endif 
