#ifndef BARSZCZ_SOSNOWSKIEGO_HPP
#define BARSZCZ_SOSNOWSKIEGO_HPP 

#include "roslina.hpp"

class BarszczSosnowskiego : public Roslina {
private:
	const char* NAZWA = "Barszcz Sosnowskiego";
public:
	BarszczSosnowskiego(Swiat* swiat, int x, int y);
	virtual Organizm* stworzKopie() override;
	virtual const char* getNazwa() override;
	virtual void kolizja(Organizm* organizm, int, int) override;
};

#endif
