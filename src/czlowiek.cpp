#include "../headers/czlowiek.hpp"
#include "../stale.hpp"


Czlowiek::Czlowiek(Swiat* swiat, int x, int y) : Zwierze(swiat, CZLOWIEK_SYMBOL, CZLOWIEK_ID, CZLOWIEK_SILA, CZLOWIEK_INICJATYWA, x, y) {
	this->turaUzyciaCalopalenia = 0;
}

int Czlowiek::getTuraUzyciaCalopalenia() {
	return turaUzyciaCalopalenia;
}

void Czlowiek::akcja() {
	std::cout << "STEROWANIE: strzalki - ruch";
	if (this->turaUzyciaCalopalenia != 0 && this->swiat->getTura() - this->getTuraUzyciaCalopalenia() < UMIEJETNOSC_ILE_TUR) 
		std::cout << ", c - calopalenie (aktywne jeszcze " << UMIEJETNOSC_ILE_TUR - (this->swiat->getTura() - this->getTuraUzyciaCalopalenia()) << " tury)" << std::endl;
	
	else 
		std::cout << ", c - calopalenie" << std::endl;
	
	std::cout << "Oczekiwanie na ruch czlowieka..." << std::endl;
	int klawisz = _getch();
	if (klawisz != K_C) klawisz = _getch(); 
	switch (klawisz) {
	case Czlowiek::K_UP:
		if (this->getY() - INDEX_POLA >= 0)
			this->setY(this->getY() - INDEX_POLA);
		break;
	case Czlowiek::K_LEFT:
		if (this->getX() - INDEX_POLA >= 0)
			this->setX(this->getX() - INDEX_POLA);
		break;
	case Czlowiek::K_RIGHT:
		if (this->getX() + INDEX_POLA < this->swiat->getSzerokosc())
			this->setX(this->getX() + INDEX_POLA);
		break;
	case Czlowiek::K_DOWN:
		if (this->getY() + INDEX_POLA < this->swiat->getWysokosc())
			this->setY(this->getY() + INDEX_POLA);
		break;
	case Czlowiek::K_C:
		if (this->turaUzyciaCalopalenia == 0 || this->swiat->getTura() - this->getTuraUzyciaCalopalenia() >= 2 * UMIEJETNOSC_ILE_TUR) 
			this->turaUzyciaCalopalenia = this->swiat->getTura();
		break;
	}
	if (this->turaUzyciaCalopalenia != 0 && this->swiat->getTura() - this->getTuraUzyciaCalopalenia() < UMIEJETNOSC_ILE_TUR) 
		this->swiat->calopalenie(this);
}

const char* Czlowiek::getNazwa() {
	return this->NAZWA;
}

Organizm* Czlowiek::stworzKopie() {
	throw; 
}

void Czlowiek::serializujS(std::ofstream* s) {
	*s << ";TURAUZYCIACALOPALENIA=" << this->getTuraUzyciaCalopalenia();
}