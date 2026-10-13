#ifndef INTERFEJS_HPP
#define INTERFEJS_HPP

#include <iostream>
#include <string.h>
#include <cstdio>

class Interfejs {
private:
	const static unsigned int MAX_LOG_LINES = 15;
	const unsigned int MIN_WIDTH = 50;

	char* log[MAX_LOG_LINES];
	const char TLO = '#';
	char const* INDEKS = "198209";
	char const* NAME = "Julia Morawska";

public:
	const unsigned int WIDTH;
	Interfejs(unsigned int width);
	~Interfejs();
	void fill(char* str);
	void pushLog(const char* msg);
	void header(int turn);
	void footer();
};

#endif
