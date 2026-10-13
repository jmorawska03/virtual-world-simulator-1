#ifndef SWIAT_HPP
#define SWIAT_HPP

#include <iostream>
#include <cmath>
#include <conio.h>
#include <stdlib.h>
#include "interfejs.hpp"
#include "linkedList.hpp"
#include "serializacja.hpp"


class Swiat : public Serializowalny {
private:
	const static char TLO = '.';
	Interfejs* interfejs;
	int n, m;
	int tura;
	LinkedList organizmy;
	Organizm* sprawdzKolizje(Organizm* organizm);
	bool czyUzytoCalopalenia;

public:
	struct Pole {
		int x, y;
	};
	class Filtr {
	public:
		Filtr();
		virtual bool sprawdz(Organizm* o) = 0;
	};
	Swiat(int n, int m, Interfejs* i);
	int getSzerokosc();
	int getWysokosc();
	int getSzerokoscInterfejsu();
	int getTura();
	bool getczyUzytoCalopalenia();
	void rysujSwiat();
	void wykonajTure();
	void dodajOrganizm(Organizm* organizm);
	void usunOrganizm(Organizm* organizm);
	void logDoInterfejsu(const char* msg);
	void setTura(int tura);
	void setczyUzytoCalopalenia(bool czyUzytoCalopalenia);
	char wolneSasiedniePola(int x, int y, Filtr* filtr = nullptr);
	Pole losoweSasiedniePole(int x, int y, Filtr* filtr = nullptr);
	Pole ewaluujNeighbours(char n);
	void calopalenie(Organizm* czlowiek);
	virtual void serializuj(std::ofstream* s) override;

	friend class DeserializatorSwiata;
};
#endif
