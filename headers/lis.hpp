#ifndef LIS_HPP
#define LIS_HPP

#include "zwierze.hpp"

class Lis : public Zwierze {
private:
	const char* NAZWA = "Lis";
	class Filtr : public Swiat::Filtr {
	private:
		Organizm* ref;
	public:
		Filtr(Organizm* ref);
		virtual bool sprawdz(Organizm* organizm) override;
	};
public:
	Lis(Swiat*, int x, int y);
	virtual void akcja() override;
	virtual const char* getNazwa() override;
	virtual Organizm* stworzKopie() override;
};

#endif
