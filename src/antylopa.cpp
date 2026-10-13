#include "../headers/antylopa.hpp"
#include "../stale.hpp"

Antylopa::Antylopa(Swiat* swiat, int x, int y) : Zwierze(swiat, ANTYLOPA_SYMBOL, ANTYLOPA_ID, ANTYLOPA_SILA, ANTYLOPA_INICJATYWA, x, y) {}

void Antylopa::akcja() {
	Zwierze::akcja();
	Zwierze::akcja();
}

bool Antylopa::sprobujUcieczki() {
	Swiat::Pole p = this->swiat->losoweSasiedniePole(this->x, this->y);
	if (p.x != 0 || p.y != 0) {
		if (rand() % 100 < SZANSA_NA_UCIECZKE) {
			char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
			this->setX(this->getX() + p.x);
			this->setY(this->getY() + p.y);
			sprintf(msg, "Antylopa ucieka na pole (%d, %d)", this->getX(), this->getY());
			this->swiat->logDoInterfejsu(msg);
			delete[] msg;
			return true;
		}
	}
	return false;
}

const char* Antylopa::getNazwa() {
	return this->NAZWA;
}

Organizm* Antylopa::stworzKopie() {
	return new Antylopa(*this);
}
