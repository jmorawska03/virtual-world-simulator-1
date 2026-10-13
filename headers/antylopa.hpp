#ifndef ANTYLOPA_HPP
#define ANTYLOPA_HPP

#include "zwierze.hpp"

class Antylopa : public Zwierze {
private:
	const char* NAZWA = "Antylopa";
public:
	Antylopa(Swiat* swiat, int x, int y);
	virtual void akcja() override;
	virtual bool sprobujUcieczki() override;
	virtual const char* getNazwa() override;
	virtual Organizm* stworzKopie() override;
};

#endif
