#include "../headers/lis.hpp"
#include "../stale.hpp"

Lis::Lis(Swiat* swiat, int x, int y) : Zwierze(swiat, LIS_SYMBOL, LIS_ID, LIS_SILA, LIS_INICJATYWA, x, y) {}

Lis::Filtr::Filtr(Organizm* ref) {
	this->ref = ref;
}

bool Lis::Filtr::sprawdz(Organizm* organizm) {
	return this->ref->getSila() >= organizm->getSila();
}

void Lis::akcja() {
	Lis::Filtr filtr(this);
	Swiat::Pole p = this->swiat->losoweSasiedniePole(this->x, this->y, &filtr);
	this->setX(this->getX() + p.x);
	this->setY(this->getY() + p.y);
}

const char* Lis::getNazwa() {
	return this->NAZWA;
}

Organizm* Lis::stworzKopie() {
	return new Lis(*this);
}
