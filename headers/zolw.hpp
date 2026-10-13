#ifndef ZOLW_HPP
#define ZOLW_HPP

#include "organizm.hpp"
#include "zwierze.hpp"

class Zolw : public Zwierze {
private:
	const char* NAZWA = "Zolw";
public:
	Zolw(Swiat* swiat, int x, int y);
	virtual void akcja() override;
	virtual bool czyOdbilAtak(Organizm* organizm) override;
	virtual const char* getNazwa() override;
	virtual Organizm* stworzKopie() override;
};

#endif
