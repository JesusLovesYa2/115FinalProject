#ifndef H_ALGO 
#define H_ALGO 
#pragma once

#include "queues.h"
//#include "ktree.h"//used by Huffman 
#include "util.h"
#include "graph.h"
#include "array.h"

#include <fstream>
#include <string>

using namespace std; 

//void encodeHuffman(string file, KTree<char>& t);
//void decodeHuffman(KTree<char>& t);

template <typename T>
class GraphAlgo {
#define GNode Pair<int,T> 
	//GNode is defined so I don't have to type as much 
	//cause I'm bad at typing 
	//also, this class does usually have other algorithms
   	//not just dijkstraSS 
	//but I removed them because I hadn't written them yet 
	//and they were taking up valuable real estate 
	Graph<T>* g;
	int rc = 0;

	void relax(int u, int v, Array<Tuple<int,int,int>*>& S, LPQ<int>& Q) {
		//if the new path is shorter than the existing one, pick it 
		int a = -1;
		int b = -1;
		//cout << u << " " << v << endl;
		for (int i = 0; i < S.get_size(); i++) {
			//cout << "Too relaxed?" << endl;
			if (S.get(i)->x == u) a = i;
			if (S.get(i)->x == v) b = i;
		}
		if (a == -1 || b == -1) die("No vertex found to relax.");
		cout << S.get(b)->y << " > " << S.get(a)->y << " + " << g->get_edge(u,v) << endl;
		if (S.get(b)->y > S.get(a)->y + g->get_edge(u,v)) {
			S.get(b)->y = S.get(a)->y + g->get_edge(u,v);
			S.get(b)->z = u;
			rc++;
		}
		//cout << "Before prio" << endl;
		Q.set_prio(S.get(b)->x, S.get(b)->y);
		//cout << "After prio" << endl;
	}

	public:
	//		Constructor 
	GraphAlgo(Graph<T>* gp) {
		g = gp;
	}

	//		Algos 
	Graph<T>* dijkstraSS(int n) {
		//cout << "dSS algo.h" << endl;
		//n is the name of the source GNode, not its value 
		//setting up 
		Array<GNode*>* V = g->get_nodes();
		Array<Tuple<int,int,int>*> S(V->get_size(),nullptr);
					//name,distance,predecessor 
		for (int i = 0; i < S.get_size(); i++) {
			//cout << "dSS algo.h loop 1" << endl;
			Tuple<int,int,int>* temp = new Tuple<int,int,int>(-1,99999,-2);//-2 is NIL 
			S.place(temp,i);
			temp = nullptr;
			delete temp;
		}
		//still setting up 
		//LPQ is a List-based Priority Queue (see queues.h) 
		LPQ<int> Q;//int is name, prio is distance 
		Q.set_x_n(0);//min PQ 
		for (int i = 0; i < V->get_size(); i++) {
			//cout << "dSS algo.h loop 2" << endl;
			Q.push(V->get(i)->x,99999);
			S.get(i)->x = V->get(i)->x;
			if (V->get(i)->x == -1) die("Vertex has invalid name.");
			if (V->get(i)->x == n) {
				//die("We did it?");
				S.get(i)->y = 0;
				S.get(i)->z = -1;
				Q.set_prio(V->get(i)->x, 0);
				if (Q.peek() != n) die("set_prio?");
			}
		}
		if (Q.peek() != n) die("set_prio?");
		//the algorithm, at long last 
		while (Q.get_size()) {
			//cout << "dSS algo.h loop 3" << endl;
			int u = Q.pop();
			//cout << u << endl;
			Array<GNode>* a = g->get_adjacent(u);
			if (!a->get_size()) {
				//g->print();
				//die("get_adjacent?");
			}
			for (int i = 0; i < a->get_size(); i++) {
				//cout << "dSS algo.h loop infinite?" << endl;
				relax(u,a->get(i).x,S,Q);
			}
			delete a;
		}

		//building the output 
		Graph<T>* rg = new Graph<T>;//the returned Graph 
		Array<int> names(V->get(V->get_size() - 1)->x + 1,-1);
		for (int i = 0; i < V->get_size(); i++) {
			//cout << "dSS algo.h loop 4" << endl;
			cout << rg->insert(V->get(i)->y) << " ";
			cout << names.place(i,V->get(i)->x) << endl;
		}
		for (int i = 0; i < S.get_size(); i++) {
			//cout << "dSS algo.h loop 5" << endl;
			int z = S.get(i)->z;
			cout << z << " ";
			if (z >= 0) cout << rg->connect(i,names.get(z));
			cout << endl;
		}

		for (int i = 0; i < S.get_size(); i++) {
			//cout << "dSS algo.h loop 6" << endl;
			cout << S.get(i)->x << ": " << S.get(i)->y << "\t";
			cout << S.get(i)->z << endl;
		}

		//cleanup 
		V = nullptr;
		delete V;
		for (int i = 0; i < S.get_size(); i++) {
			//cout << "dSS algo.h loop 7" << endl;
			delete S.get(i);
		}
		cout << rc << endl;
		if (!rg->count_edges()) die("Empty return Graph");
		return rg;
	}
#undef GNode 
};

#endif 
