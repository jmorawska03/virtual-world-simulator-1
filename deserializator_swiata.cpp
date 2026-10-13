#include "deserializator_swiata.hpp"
#include "stale.hpp"

DeserializatorSwiata::DeserializatorSwiata(Swiat* swiat) {
	this->swiat = swiat;
}

void DeserializatorSwiata::deserializuj(std::ifstream* s) {
	char klucz[MAX], wartosc[MAX];
	char klasa[MAX] = "";
	Organizm* organizm = nullptr;
	while (s->getline(klucz, MAX, '=') && s->getline(wartosc, MAX, ';')) {
		if (strcmp(klucz, "KLASA") == 0) 
			strcpy(klasa, wartosc);

		if (strcmp(klasa, "Swiat") == 0) {
			if (strcmp(klucz, "TURA") == 0) 
				swiat->tura = atoi(wartosc);
			else if (strcmp(klucz, "N") == 0)
				swiat->n = atoi(wartosc);
			else if (strcmp(klucz, "M") == 0)
				swiat->m = atoi(wartosc);
			else if (strcmp(klucz, "CZYUZYTOCALOPALENIA") == 0)
				swiat->czyUzytoCalopalenia = atoi(wartosc);
			continue;
		}

		if (strcmp(klucz, "KLASA") == 0) {
			if (strcmp(wartosc, "Antylopa") == 0) 
				organizm = new Antylopa(swiat, 0, 0);
			else if (strcmp(wartosc, "Barszcz Sosnowskiego") == 0)
				organizm = new BarszczSosnowskiego(swiat, 0, 0);
			else if (strcmp(wartosc, "Czlowiek") == 0) 
				organizm = new Czlowiek(swiat, 0, 0);
			else if (strcmp(wartosc, "Guarana") == 0)
				organizm = new Guarana(swiat, 0, 0);
			else if (strcmp(wartosc, "Lis") == 0)
				organizm = new Lis(swiat, 0, 0);
			else if (strcmp(wartosc, "Mlecz") == 0)
				organizm = new Mlecz(swiat, 0, 0);
			else if (strcmp(wartosc, "Owca") == 0)
				organizm = new Owca(swiat, 0, 0);
			else if (strcmp(wartosc, "Trawa") == 0)
				organizm = new Trawa(swiat, 0, 0);
			else if (strcmp(wartosc, "Wilcze Jagody") == 0)
				organizm = new WilczeJagody(swiat, 0, 0);
			else if (strcmp(wartosc, "Wilk") == 0)
				organizm = new Wilk(swiat, 0, 0);
			else if (strcmp(wartosc, "Zolw") == 0) 
				organizm = new Zolw(swiat, 0, 0);
			
			swiat->dodajOrganizm(organizm);
			continue;
		}

		if (organizm != nullptr) {
			if (strcmp(klucz, "SILA") == 0) 
				organizm->sila = atoi(wartosc);
			else if (strcmp(klucz, "INICJATYWA") == 0)
				organizm->inicjatywa = atoi(wartosc);
			else if (strcmp(klucz, "X") == 0)
				organizm->x = atoi(wartosc);
			else if (strcmp(klucz, "Y") == 0) 
				organizm->y = atoi(wartosc);
			else if (strcmp(klucz, "WYLACZONY") == 0) 
				organizm->wylaczonyZTury = atoi(wartosc);
			else if (strcmp(klucz, "TURAUZYCIACALOPALENIA") == 0)
				dynamic_cast<Czlowiek*>(organizm)->turaUzyciaCalopalenia = atoi(wartosc);
		}

	}
}