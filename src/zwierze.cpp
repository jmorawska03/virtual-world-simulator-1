#include "../headers/zwierze.hpp"
#include "../stale.hpp"

Zwierze::Zwierze(Swiat* swiat, char symbol, unsigned int id, int sila, int inicjatywa, int x, int y) : Organizm(swiat, symbol, id, sila, inicjatywa, x, y) {}

void Zwierze::akcja() {
	int xd = rand() % WYMIARY_SIATKI - INDEX_POLA;
	int yd = rand() % WYMIARY_SIATKI - INDEX_POLA;

	int w = this->swiat->getSzerokosc();
	int h = this->swiat->getWysokosc();

	if (this->getX() <= 0) xd = abs(xd);
	if (this->getY() <= 0) yd = abs(yd);

	if (this->getX() >= w - BIT_ZNAKU) xd = -abs(xd);
	if (this->getY() >= h - BIT_ZNAKU) yd = -abs(yd);

	this->setX(this->getX() + xd);
	this->setY(this->getY() + yd);
}

const char* Zwierze::getNazwa() {
	return nullptr;
}

void Zwierze::kolizja(Organizm* organizm, int poprzedniX, int poprzedniY) {
	char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
	sprintf(msg, "Kolizja <<%s>> z <<%s>>.", this->getNazwa(), organizm->getNazwa());
	this->swiat->logDoInterfejsu(msg);
	delete[] msg;

	Zwierze* castZwierze = dynamic_cast<Zwierze*>(organizm);
	Roslina* castRoslina = dynamic_cast<Roslina*>(organizm);
	if (castZwierze != nullptr) {
		if (this->ID == organizm->ID) {
			Swiat::Pole p = this->swiat->losoweSasiedniePole(this->x, this->y);
			if (p.x == 0 && p.y == 0) return;

			bool wylaczonyBackup = getWylaczonyzTury();
			this->setWylaczonyzTury(true);
			Zwierze* potomek = dynamic_cast<Zwierze*>(this->stworzKopie());
			this->setWylaczonyzTury(false);
			potomek->setX(p.x + this->getX());
			potomek->setY(p.y + this->getY());
			potomek->setWylaczonyzTury(wylaczonyBackup);
			this->swiat->dodajOrganizm(potomek);

			char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
			sprintf(msg, "<<%s>> rozmnozyl sie!", potomek->getNazwa());
			this->swiat->logDoInterfejsu(msg);
			delete[] msg;
		}
		else {
			if (organizm->czyOdbilAtak(this)) {
				char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
				sprintf(msg, "Organizm <<%s>> odbil atak!", organizm->getNazwa());
				this->swiat->logDoInterfejsu(msg);
				this->setX(poprzedniX);
				this->setY(poprzedniY);
				return;
			}
			if (organizm->sprobujUcieczki())
				return;

			Organizm* zabity = this->getSila() >= organizm->getSila() ? organizm : this;
			Organizm* zwyciezca = zabity == organizm ? this : organizm;
			char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
			sprintf(msg, "<<%s>> zabija <<%s>>", zwyciezca->getNazwa(), zabity->getNazwa());
			this->swiat->logDoInterfejsu(msg);
			this->swiat->usunOrganizm(zabity);
			delete[] msg;
		}
	}
	else if (castRoslina != nullptr) {
		char* msg = new char[this->swiat->getSzerokoscInterfejsu() * ZWIEKSZENIE_ROZMIARU_KROTNOSC];
		sprintf(msg, "<<%s>> zjada <<%s>>.", this->getNazwa(), organizm->getNazwa());
		Swiat* swiat = this->swiat;
		swiat->logDoInterfejsu(msg);
		organizm->kolizja(this, organizm->getX(), organizm->getY());
		swiat->usunOrganizm(organizm);
		delete[] msg;
	}
}
