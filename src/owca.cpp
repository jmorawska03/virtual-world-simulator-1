#include "../headers/owca.hpp"
#include "../stale.hpp"


Owca::Owca(Swiat* swiat, int x, int y) : Zwierze(swiat, OWCA_SYMBOL, OWCA_ID, OWCA_SILA, OWCA_INICJATYWA, x, y) {}

const char* Owca::getNazwa() {
	return this->NAZWA;
}

Organizm* Owca::stworzKopie() {
	return new Owca(*this);
}
