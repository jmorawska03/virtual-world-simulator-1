#include "../headers/guarana.hpp"
#include "../stale.hpp"

Guarana::Guarana(Swiat* swiat, int x, int y) : Roslina(swiat, GUARANA_SYMBOL, GUARANA_ID, GUARANA_SILA, x, y) {}

Organizm* Guarana::stworzKopie() {
	return new Guarana(*this);
}

const char* Guarana::getNazwa() {
	return this->NAZWA;
}

void Guarana::kolizja(Organizm* organizm, int, int) {
	char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
	sprintf(msg, "<<%s>> dodaje <<%s>> 3 sily!", this->getNazwa(), organizm->getNazwa());
	this->swiat->logDoInterfejsu(msg);
	delete[] msg;
}
