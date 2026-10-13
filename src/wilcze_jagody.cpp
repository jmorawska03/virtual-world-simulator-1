#include "../headers/wilcze_jagody.hpp"
#include "../stale.hpp"

WilczeJagody::WilczeJagody(Swiat* swiat, int x, int y) : Roslina(swiat, JAGODY_SYMBOL, JAGODY_ID, JAGODA_SILA, x, y) {}

Organizm* WilczeJagody::stworzKopie() {
	return new WilczeJagody(*this);
}

const char* WilczeJagody::getNazwa() {
	return this->NAZWA;
}

void WilczeJagody::kolizja(Organizm* organizm, int, int) {
	char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
	sprintf(msg, "<<%s>> ginie od zjedzenia jagod!", organizm->getNazwa());
	this->swiat->logDoInterfejsu(msg);
	this->swiat->usunOrganizm(organizm);
	delete[] msg;
}
