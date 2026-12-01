#ifndef QUEUES_H
#define QUEUES_H

#include "array.h"
#include "list.h" 

template <typename T>
class Queue {
	//Array-based Queue 
	Array<T>* a;

	public:
	Queue() {
		a = new Array<T>;
	}

	~Queue() {
		delete a;
	}

	int get_size() const {
		return a->get_size();
	}
	Array<T>* get_in() {
		//get the internal Array structure 
		return a;//don't use this (unless you need it, ig) 
	}

	void print() const {
		a->print();
	}

	void push(T d) {
		//insert at end 
		a->push_back(d);
	}

	T pop() {
		//delete at front 
		T d = a->get(0);
		a->pop_front();
		return d;
	}

	T peek() const {
		//see what the next pop will return 
		return a->get(0);
	}

	void clear() {
		//delete everything 
		a->clear();
	}
};



template <typename T>
class Deque {
	//Array-based Double-Ended Queue 
	Array<T>* a;

	public:
	Deque() {
		a = new Array<T>;
	}

	~Deque() {
		delete a;
	}

	int get_size() const {
		return a->get_size();
	}
	Array<T>* get_in() {
		return a;//don't use this 
	}

	void print() const {
		a->print();
	}

	void push_front(T d) {
		a->push_front(d);
	}
	void push_back(T d) {
		a->push_back(d);
	}

	T pop_front() {
		T d = a->get(0);
		a->pop_front();
		return d;
	}
	T pop_back() {
		T d = a->get(a->get_size() - 1);
		a->pop_back();
		return d;
	}

	T peek_front() const {
		return a->get(0);
	}
	T peek_back() const {
		return a->get(a->get_size() - 1);
	}

	void clear() {
		a->clear();
	}
};

template <typename T>
class LQueue {
	//List-based Queue 
	List<T>* l;

	public:
	LQueue() {
		l = new List<T>;
	}

	~LQueue() {
		delete l;
	}

	int get_size() const {
		return l->get_size();
	}
	List<T>* get_in() {
		return l;//don't use this 
	}

	void print() const {
		l->print();
	}

	void push(T d) {
		l->push_back(d);
	}

	T pop() {
		T d = l->get(1);
		l->pop_front();
		return d;
	}

	T peek() const {
		return l->get(1);
	}

	void clear() {
		l->clear();
	}
};

template <typename T>
class LDeque {
	//List-based Double-Ended Queue 
	List<T>* l;

	public:
	LDeque() {
		l = new List<T>;
	}

	~LDeque() {
		delete l;
	}

	int get_size() const {
		return l->get_size();
	}
	List<T>* get_in() {
		return l;//don't use this 
	}

	void print() const {
		l->print();
	}

	void push_front(T d) {
		l->push_front(d);
	}
	void push_back(T d) {
		l->push_back(d);
	}

	T pop_front() {
		T d = l->get(1);
		l->pop_front();
		return d;
	}
	T pop_back() {
		T d = l->get(l->get_size() - 1);
		l->pop_back();
		return d;
	}

	T peek_front() const {
		return l->get(1);
	}
	T peek_back() const {
		return l->get(l->get_size() - 1);//todo - might be oboe 
	}

	void clear() {
		l->clear();
	}
};

template <typename T>
struct PQNode {
	T data;
	int prio;
	bool isMax = true;//used for sorting 

	PQNode() {
		prio = -1;
	}
	PQNode(T v, int p, bool b = true) {
		data = v;
		prio = p;
		isMax = b;
	}
	
	//the price paid so that PQ and LPQ can use normal push_in() calls 
	bool operator<(PQNode& q) {
		bool r = prio < q.prio;
		if (isMax) r = prio > q.prio;
		return r;
	}
	bool operator>=(PQNode& q) {
		bool r = prio >= q.prio;
		if (isMax) r = prio <= q.prio;
		return r;
	}
	bool operator>(PQNode& q) {
		bool r = prio > q.prio;
		if (isMax) r = prio < q.prio;
		return r;
	}
	bool operator<=(PQNode& q) {
		bool r = prio <= q.prio;
		if (isMax) r = prio >= q.prio;
		return r;
	}
};

template <typename T>
class PQ {
	//Array-based Priority Queue 
	Array<PQNode<T>>* a;
	bool isMax = true;

	public:
	PQ() {
		a = new Array<PQNode<T>>;
	}

	~PQ() {
		delete a;
	}

	int get_size() const {
		return a->get_size();
	}
	Array<PQNode<T>>* get_in() {
		return a;//don't use this 
	}
	bool is_max() const {
		return isMax;
	}

	bool set_prio(T d, int p) {
		//find PQNode with value d, remove it, and reinsert it with a new priority p 
		bool r = 1;
		//cout << "Before find" << endl;
		int pos = find(d);
		//cout << "After find" << endl;
		if (find == -1) r = 0;
		if (!(a->pop_at(pos))) r = 0;
		return r && push(d,p);
	}

	void set_x_n(bool b) {
		//set max or min 
		isMax = b;//1 is max, 0 is min 
	}

	void print() {
		a->print();
	}

	bool push(T d, int p) {
		PQNode<T> n(d,p,isMax);
		return a->push_in(n);
	}

	T pop() {
		T d = a->get(0).data;
		a->pop_front();
		return d;
	}

	T peek() const {
		return a->get(0);
	}

	void clear() {
		a->clear();
	}

	int find(T v) {
		int r = -1;
		for (int i = 0; i < a->get_size(); i++) {
			if (a->get(i).data == v) r = i;
		}
		return r;
	}
};

template <typename T>
class LPQ {
	//List-based Priority Queue 
	List<PQNode<T>>* l;
	bool isMax = true;

	public:
	LPQ() {
		l = new List<PQNode<T>>;
	}

	~LPQ() {
		delete l;
	}

	int get_size() const {
		return l->get_size();
	}
	List<T>* get_in() {
		return l;//don't use this 
	}
	bool is_max() const {
		return isMax;
	}
	
	bool set_prio(T d, int p) {
		bool r = 1;
		bool r2 = 0;
		//cout << "Before find" << endl;
		int pos = find(d);
		//cout << "After find" << endl;
		if (pos == -1) r = 0;
		else {
			//cout << "start else" << endl;
			l->pop_at(pos);
			//cout << "mid else" << endl;
			r2 = push(d,p);
			//cout << "end else" << endl;
		}
		//cout << "never?" << endl;
		return r && r2;
	}
	void set_x_n(bool b) {
		isMax = b;//1 is max, 0 is min 
	}

	void print() const {
		l->print();
	}

	bool push(T d, int p) {
		PQNode<T> n(d,p,isMax);
		//cout << "Before push..." << endl;
		return l->push_in(n);
	}

	T pop() {
		T d = l->get(1).data;
		l->pop_front();
		return d;
	}

	T peek() const {
		return l->get(1).data;
	}

	void clear() {
		l->clear();
	}

	int find(T v) {
		int r = -1;
		for (int i = 1; i <= l->get_size(); i++) {
			if (l->get(i).data == v) r = i;
		}
		return r;
	}
};


#endif 



