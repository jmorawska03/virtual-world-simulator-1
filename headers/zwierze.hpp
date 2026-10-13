#ifndef ZWIERZE_HPP
#define ZWIERZE_HPP


#include <cstdlib>
#include "organizm.hpp"
#include "roslina.hpp"

class Zwierze : public Organizm {
public:
	Zwierze(Swiat* swiat, char symbol, unsigned int id, int sila, int inicjatywa, int x, int y);
	virtual void akcja() override;
	virtual void kolizja(Organizm* organizm, int poprzedniX, int poprzedniY) override;
	virtual const char* getNazwa() override;

};

#endif
