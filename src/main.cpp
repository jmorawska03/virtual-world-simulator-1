#include <iostream>
#include <conio.h>
#include <fstream>
#include "../stale.hpp"
#include "../headers/swiat.hpp"
#include "../headers/interfejs.hpp"
#include "../headers/wilk.hpp"
#include "../headers/owca.hpp"
#include "../headers/zolw.hpp"
#include "../headers/antylopa.hpp"
#include "../headers/lis.hpp"
#include "../headers/trawa.hpp"
#include "../headers/guarana.hpp"
#include "../headers/mlecz.hpp"
#include "../headers/wilcze_jagody.hpp"
#include "../headers/barszcz_sosnowskiego.hpp"
#include "../headers/czlowiek.hpp"
#include "../deserializator_swiata.hpp"

int main(int argc, const char** argv) {
	srand(time(0));

	unsigned int n = 0, m = 0;
	char nazwaPliku[MAX];
	Interfejs i(n);
	Swiat swiat = Swiat(n, m, &i);
	std::cout << "Wprowadz nazwe pliku do zapisywania lub odczytania swiata: ";
	std::cin >> nazwaPliku;
	std::ifstream s(nazwaPliku);

	if (s.good()) {
		DeserializatorSwiata ds(&swiat);
		ds.deserializuj(&s);
	}
	else {
		std::cout << "Podaj wymiary planszy (format: n m): ";
		std::cin >> n >> m;
		swiat = Swiat(n, m, &i);
		swiat.dodajOrganizm(new Wilk(&swiat, 1, 1));
		swiat.dodajOrganizm(new Wilk(&swiat, 2, 2));
		swiat.dodajOrganizm(new Owca(&swiat, 9, 9));
		swiat.dodajOrganizm(new Owca(&swiat, 6, 2));
		swiat.dodajOrganizm(new Owca(&swiat, 5, 9));
		swiat.dodajOrganizm(new Zolw(&swiat, 5, 7));
		swiat.dodajOrganizm(new Zolw(&swiat, 4, 7));
		swiat.dodajOrganizm(new Zolw(&swiat, 6, 7));
		swiat.dodajOrganizm(new Antylopa(&swiat, 0, 0));
		swiat.dodajOrganizm(new Antylopa(&swiat, 9, 6));
		swiat.dodajOrganizm(new Antylopa(&swiat, 4, 4));
		swiat.dodajOrganizm(new Lis(&swiat, 3, 1));
		swiat.dodajOrganizm(new Lis(&swiat, 4, 1));
		swiat.dodajOrganizm(new Lis(&swiat, 5, 1));
		swiat.dodajOrganizm(new Trawa(&swiat, 6, 1));
		swiat.dodajOrganizm(new Guarana(&swiat, 3, 5));
		swiat.dodajOrganizm(new Mlecz(&swiat, 3, 5));
		swiat.dodajOrganizm(new WilczeJagody(&swiat, 2, 5));
		swiat.dodajOrganizm(new BarszczSosnowskiego(&swiat, 4, 3));
		swiat.dodajOrganizm(new Czlowiek(&swiat, 5, 5));
	}

	while(true) {
		system("cls");
		swiat.wykonajTure();
		std::ofstream o(nazwaPliku);
		swiat.serializuj(&o);
		s.close();
	}

	return 0;
}
