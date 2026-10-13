#ifndef CZLOWIEK_HPP
#define CZLOWIEK_HPP

#include <conio.h>
#include "zwierze.hpp"

class Czlowiek : public Zwierze {
	private:
		const char* NAZWA = "Czlowiek";
		int turaUzyciaCalopalenia;
	protected:
		virtual void serializujS(std::ofstream* s) override;

	public:
		static const int K_UP = 72, K_LEFT = 75, K_RIGHT = 77, K_DOWN = 80, K_C = 99;
		Czlowiek(Swiat* swiat, int x, int y);
		virtual void akcja() override;
		virtual const char* getNazwa() override;
		virtual Organizm* stworzKopie();
		int getTuraUzyciaCalopalenia();

	friend class DeserializatorSwiata;
};

#endif

