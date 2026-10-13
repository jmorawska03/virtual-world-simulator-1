#include "../headers/barszcz_sosnowskiego.hpp"
#include "../stale.hpp"

BarszczSosnowskiego::BarszczSosnowskiego(Swiat* swiat, int x, int y) : Roslina(swiat, BARSZCZ_SYMBOL, BARSZCZ_ID, BARSZCZ_SILA, x, y) {}

Organizm* BarszczSosnowskiego::stworzKopie() {
	return new BarszczSosnowskiego(*this);
}

const char* BarszczSosnowskiego::getNazwa() {
	return this->NAZWA;
}

void BarszczSosnowskiego::kolizja(Organizm* organizm, int, int) {
	char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
	sprintf(msg, "<<%s>> ginie od zjedzenia baszczu!", organizm->getNazwa());
	this->swiat->logDoInterfejsu(msg);
	this->swiat->usunOrganizm(organizm);
	delete[] msg;
}

