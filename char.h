#ifndef H_CHAR 
#define H_CHAR 

#include "map.h"
#include "mapToGraph.h"

using namespace std;

class Character {
	Pair<int,int> pos;//position, in (r,c) 
	Graph<char>* g;//full graph, w/ weights tailored to this Character 
	Graph<char>* p;//path from dijkstraSS 
	Map* m;//the map shared between 4 Characters and the Display 
	char c;//this Character's name 

	public:
	Character(char nc, Map* nm) {
		c = nc;
		m = nm;
		mapToGraph(*m,c,g);
		pos = m->getStart(c);
		p = nullptr;
	}
	~Character() {
		delete g;
		delete m;
	}

	Pair<int,int> get_pos() const {
		return pos;
	}

	Graph<char>* get_path() {
		return p;
	}

	void go_to(int row, int col) {
		//TODO 
		cout << "Empty method go_to(int,int)" << endl;
	}
};

#endif 
