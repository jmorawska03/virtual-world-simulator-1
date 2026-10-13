#ifndef WILCZE_JAGODY_HPP
#define WILCZE_JAGODY_HPP

#include "roslina.hpp"

class WilczeJagody : public Roslina {
	private:
		const char* NAZWA = "Wilcze Jagody";
	public:
		WilczeJagody(Swiat* swiat, int x, int y);
		virtual Organizm* stworzKopie() override;
		virtual const char* getNazwa() override;
		virtual void kolizja(Organizm* organizm, int, int) override;
};

#endif
