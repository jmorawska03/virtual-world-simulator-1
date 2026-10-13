#include "../headers/trawa.hpp"
#include "../stale.hpp"

Trawa::Trawa(Swiat* swiat, int x, int y) : Roslina(swiat, TRAWA_SYMBOL, TRAWA_ID, TRAWA_SILA, x, y) {}

Organizm* Trawa::stworzKopie() {
	return new Trawa(*this);
}

const char* Trawa::getNazwa() {
	return this->NAZWA;
}
