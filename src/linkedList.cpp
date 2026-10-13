#include "../headers/linkedList.hpp"

Node::Node(Organizm* main) {
	this->organizm = main;
	this->next = nullptr;
}

LinkedList::LinkedList() {
	this->root = nullptr;
}

LinkedList::LinkedList(Organizm* root) {
	this->root = new Node(root);
}

LinkedList::~LinkedList() {
	Node* node = this->root;
	while (node != nullptr) {
		Node* temp = node->next;
		delete node->organizm;
		delete node;
		node = temp;
	}
}

Node* LinkedList::first() {
	return this->root;
}

void LinkedList::add(Organizm* organizm) {
	if (root == nullptr) {
		root = new Node(organizm);
		return;
	}

	if (organizm->getInicjatywa() > this->root->organizm->getInicjatywa()) {
		Node* tRoot = this->root;
		this->root = new Node(organizm);
		this->root->next = tRoot;
		return;
	}

	Node* temp = this->root->next;
	Node* tempPrev = this->root;
	while (temp != nullptr && organizm->getInicjatywa() <= temp->organizm->getInicjatywa()) {
		tempPrev = temp;
		temp = temp->next;
	}
	tempPrev->next = new Node(organizm);
	tempPrev->next->next = temp;
}

bool LinkedList::remove(Organizm* organizm) {
	Node* prev = nullptr;
	Node* node = this->root;
	while (node != nullptr) {
		if (node->organizm == organizm) {
			if (prev != nullptr) {
				prev->next = node->next;
			}
			else {
				root = node->next;
			}
			delete node->organizm;
			delete node;
			return true;
		}
		prev = node;
		node = node->next;
	}
	return false;
}

bool LinkedList::remove(int index) {
	if (index == 0) {
		if (root == nullptr)
			return false;
		Node* temp = root->next;
		delete root->organizm;
		delete root;
		root = temp;
		return true;
	}

	Node* prev = nullptr;
	Node* node = root;
	int i = 0;
	while (i != index) {
		prev = node;
		if ((node = node->next) == nullptr) {
			return false;
		}
		i++;
	}

	prev->next = node->next;
	delete node->organizm;
	delete node;

	return true;
}
