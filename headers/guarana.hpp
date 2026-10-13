#ifndef GUARANA_HPP
#define GUARANA_HPP

#include "roslina.hpp"

class Guarana : public Roslina {
private:
	const char* NAZWA = "Guarana";
public:
	Guarana(Swiat* swiat, int x, int y);
	virtual Organizm* stworzKopie() override;
	virtual const char* getNazwa() override;
	virtual void kolizja(Organizm* organizm, int, int) override;
};

#endif
