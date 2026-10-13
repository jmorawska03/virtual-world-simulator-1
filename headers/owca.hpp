#ifndef OWCA_HPP
#define OWCA_HPP
#include "zwierze.hpp"

class Owca : public Zwierze {
private:
	const char* NAZWA = "Owca";
public:
	Owca(Swiat* swiat, int x, int y);
	virtual const char* getNazwa() override;
	virtual Organizm* stworzKopie() override;
};
#endif
