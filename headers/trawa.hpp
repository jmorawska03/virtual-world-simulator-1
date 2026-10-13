#ifndef TRAWA_HPP
#define TRAWA_HPP

#include "roslina.hpp"

class Trawa : public Roslina {
private:
	const char* NAZWA = "Trawa";
public:
	Trawa(Swiat* swiat, int x, int y);
	virtual const char* getNazwa() override;
	virtual Organizm* stworzKopie() override;

};

#endif
