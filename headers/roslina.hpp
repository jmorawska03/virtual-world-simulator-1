#ifndef ROSLINA_HPP
#define ROSLINA_HPP

#include "organizm.hpp"
#include "zwierze.hpp"

class Roslina : public Organizm {
public:
	Roslina(Swiat* swiat, char symbol, unsigned int id, int sila, int x, int y);
	virtual void akcja() override;
	virtual const char* getNazwa() override;
	virtual void kolizja(Organizm* organizm, int poprzedniX, int  poprzedniY) override;
	virtual int prawdpodobienstwoZasiania();
};

#endif 
