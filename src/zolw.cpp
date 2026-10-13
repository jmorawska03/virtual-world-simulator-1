#include "../headers/zolw.hpp"
#include "../stale.hpp"


Zolw::Zolw(Swiat* swiat, int x, int y) : Zwierze(swiat, ZOLW_SYMBOL, ZOLW_ID, ZOLW_SILA, ZOLW_INICJATYWA, x, y) {}

void Zolw::akcja() {
	if (rand() % 100 < ZMIANA_POLOZENIA)
		Zwierze::akcja();
}

bool Zolw::czyOdbilAtak(Organizm* organizm) {
	return organizm->getSila() < ODPARCIE_ATAKU_SILA;
}

const char* Zolw::getNazwa() {
	return this->NAZWA;
}

Organizm* Zolw::stworzKopie() {
	return new Zolw(*this);
}
