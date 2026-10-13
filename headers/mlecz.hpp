#ifndef MLECZ_HPP
#define MLECZ_HPP

#include "roslina.hpp"

class Mlecz : public Roslina {
private:
	const char* NAZWA = "Mlecz";
public:
	Mlecz(Swiat* swiat, int x, int y);
	virtual Organizm* stworzKopie() override;
	virtual const char* getNazwa() override;
	virtual void akcja() override;
};

#endif
