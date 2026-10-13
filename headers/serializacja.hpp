#ifndef SERIALIZACJA_HPP 
#define SERIALIZACJA_HPP

#include <fstream>

class Deserializator {
public:
	virtual void deserializuj(std::ifstream* s) = 0;
};

class Serializowalny {
public:
	virtual void serializuj(std::ofstream* s) = 0;
};

#endif