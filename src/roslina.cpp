#include "../headers/roslina.hpp"
#include "../stale.hpp"

Roslina::Roslina(Swiat* swiat, char symbol, unsigned int id, int sila, int x, int y) : Organizm(swiat, symbol, id, sila, INICJATYWA_ROSLINY, x, y) {}

const char* Roslina::getNazwa() {
	return nullptr;
}

void Roslina::akcja() {
	if (rand() % 100 < this->prawdpodobienstwoZasiania()) {
		Swiat::Pole p = this->swiat->losoweSasiedniePole(this->x, this->y);
		if (p.x == 0 && p.y == 0) return;

		this->setWylaczonyzTury(true);
		Roslina* r = dynamic_cast<Roslina*>(this->stworzKopie());
		this->setWylaczonyzTury(false);
		r->setX(r->getX() + p.x);
		r->setY(r->getY() + p.y);
		r->setWylaczonyzTury(true);
		this->swiat->dodajOrganizm(r);

		char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
		sprintf(msg, "<<%s>> rozprzestrzenil sie!", r->getNazwa());
		this->swiat->logDoInterfejsu(msg);
		delete[] msg;

	}
}

void Roslina::kolizja(Organizm* organizm, int poprzedniX, int poprzedniY) {}

int Roslina::prawdpodobienstwoZasiania() {
	return 100 / LICZBA_ROSLIN;
}
