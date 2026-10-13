#include "../headers/organizm.hpp"

Organizm::Organizm(Swiat* swiat, char symbol, unsigned int id, int sila, int inicjatywa, int x, int y) : ID(id), SYMBOL(symbol) {
	this->swiat = swiat;
	this->sila = sila;
	this->inicjatywa = inicjatywa;
	this->x = x;
	this->y = y;
	this->wylaczonyZTury = false;
}

void Organizm::rysowanie(char** ekran) {
	if (x >= this->swiat->getSzerokosc() || y >= this->swiat->getWysokosc() || this->x < 0 || this->y < 0)
		return;
	ekran[y][x] = SYMBOL;
}

bool Organizm::sprobujUcieczki() {
	return false;
}

bool Organizm::czyOdbilAtak(Organizm* organizm) {
	return false;
}

void Organizm::wlacz() {
	this->wylaczonyZTury = false;
}

bool Organizm::czyWylaczony() {
	bool wylaczony = this->wylaczonyZTury;
	this->wylaczonyZTury = true;
	return wylaczony;
}

void Organizm::serializuj(std::ofstream* s) {
	*s << "KLASA=" << this->getNazwa() << ";SILA=" << this->sila << ";INICJATYWA=" << this->inicjatywa << ";X=" << this->x << ";Y=" << this->y << ";WYLACZONY=" << this->wylaczonyZTury;
	this->serializujS(s);
	*s << ";";
}

void Organizm::serializujS(std::ofstream* s) {}

int Organizm::getSila() {
	return sila;
}

int Organizm::getInicjatywa() {
	return inicjatywa;
}

int Organizm::getX() {
	return x;
}

int Organizm::getY() {
	return y;
}

bool Organizm::getWylaczonyzTury() {
	return wylaczonyZTury;
}

void Organizm::setSila(int sila) {
	this->sila = sila;
}

void Organizm::setX(int x) {
	this->x = x;
}

void Organizm::setY(int y) {
	this->y = y;
}

void Organizm::setWylaczonyzTury(bool wylaczonyZTury) {
	this->wylaczonyZTury = wylaczonyZTury;
}