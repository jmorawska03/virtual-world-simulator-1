#ifndef WILK_HPP
#define WILK_HPP

#include "zwierze.hpp"

class Wilk : public Zwierze {
private:
	const char* NAZWA = "Wilk";
public:
	Wilk(Swiat* swiat, int x, int y);
	virtual const char* getNazwa() override;
	virtual Organizm* stworzKopie() override;
};

#endif
