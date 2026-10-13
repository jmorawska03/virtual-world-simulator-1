
#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

class Organizm;

class Node {
public:
	Node* next;
	Organizm* organizm;
	Node(Organizm* main);
};

class LinkedList {
private:
	Node* root;
public:
	LinkedList();
	LinkedList(Organizm* root);
	~LinkedList();

	Node* first();
	void add(Organizm* organizm);
	bool remove(Organizm* organizm);
	bool remove(int index);
};

#include "organizm.hpp"
#endif
