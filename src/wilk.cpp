#include "../headers/wilk.hpp"
#include "../stale.hpp"

Wilk::Wilk(Swiat* swiat, int x, int y) : Zwierze(swiat, WILK_SYMBOL, WILK_ID, WILK_SILA, WILK_INICJATYWA, x, y) {}

const char* Wilk::getNazwa() {
	return this->NAZWA;
}

Organizm* Wilk::stworzKopie() {
	return new Wilk(*this);
}
