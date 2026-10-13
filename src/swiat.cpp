#include "../headers/swiat.hpp"
#include "../stale.hpp"

Swiat::Filtr::Filtr() {}

Organizm* Swiat::sprawdzKolizje(Organizm* organizm) {
	Node* node = this->organizmy.first();
	do {
		if (node->organizm != organizm && node->organizm->getX() == organizm->getX() && node->organizm->getY() == organizm->getY())
			return node->organizm;
	} while ((node = node->next) != nullptr);
	return nullptr;
}

Swiat::Swiat(int n, int m, Interfejs* i) : n{ n }, m{ m }, interfejs{ i }, tura{ 0 }, czyUzytoCalopalenia{ false } {}

int Swiat::getSzerokosc() {
	return n;
}

int Swiat::getWysokosc() {
	return m;
}

int Swiat::getSzerokoscInterfejsu() {
	return this->interfejs->WIDTH;
}

int Swiat::getTura() {
	return this->tura;
}

bool Swiat::getczyUzytoCalopalenia() {
	return this->czyUzytoCalopalenia;
}

void Swiat::setTura(int tura) {
	this->tura = tura;
}

void Swiat::setczyUzytoCalopalenia(bool czyUzytoCalopalenia) {
	this->czyUzytoCalopalenia = czyUzytoCalopalenia;
}

void Swiat::rysujSwiat() {
	Node* node = organizmy.first();
	if (node == nullptr) return;
	char** ekran = new char* [m];

	for (int i = 0; i < m; i++) {
		ekran[i] = new char[n + BIT_ZNAKU];
		for (int j = 0; j < n; j++) {
			ekran[i][j] = TLO;
		}
		ekran[i][n] = '\0';
	}

	do {
		node->organizm->rysowanie(ekran);
	} while ((node = node->next) != nullptr);

	for (int i = 0; i < m; i++) {
		std::cout << ekran[i] << std::endl;
		delete[] ekran[i];
	}
	delete[] ekran;
}

void Swiat::wykonajTure() {
	setTura(getTura() + NASTEPNA_TURA);
	Node* node = this->organizmy.first();
	Node* next = nullptr;
	if (node == nullptr) return;
	bool czyJestCzlowiek = false;

	do {
		if (node->organizm->ID == CZLOWIEK_ID)
			czyJestCzlowiek = true;
	} while ((node = node->next) != nullptr);

	if (!czyJestCzlowiek) {
		this->interfejs->header(getTura());
		this->rysujSwiat();
		this->interfejs->footer();
		std::cout << "Czlowiek nie zyje. Aby kontynuowac" << " symulacje, nacisnij dowolny przycisk..." << std::endl;
		int _ = _getch();
	}

	node = this->organizmy.first();
	while (node != nullptr) {
		next = node->next;
		if (!node->organizm->czyWylaczony()) {
			int px = node->organizm->getX();
			int py = node->organizm->getY();
			if (node->organizm->ID == CZLOWIEK_ID) {
				this->interfejs->header(getTura());
				this->rysujSwiat();
				this->interfejs->footer();
			}
			node->organizm->akcja();
			Organizm* kolizja = this->sprawdzKolizje(node->organizm);

			if (kolizja != nullptr) {
				if (next != nullptr && kolizja == next->organizm)
					next = next->next;
				node->organizm->kolizja(kolizja, px, py);
			}
		}
		node = next;

		if (getczyUzytoCalopalenia()) {
			node = this->organizmy.first();
			this->setczyUzytoCalopalenia(false);
		}
	}

	node = organizmy.first();
	if (node == nullptr) return;
	do {
		node->organizm->wlacz();
	} while ((node = node->next) != nullptr);
}

void Swiat::dodajOrganizm(Organizm* organizm) {
	if (organizm != nullptr)
		organizmy.add(organizm);
}

void Swiat::usunOrganizm(Organizm* organizm) {
	organizmy.remove(organizm);
}

void Swiat::logDoInterfejsu(const char* msg) {
	this->interfejs->pushLog(msg);
}


char Swiat::wolneSasiedniePola(int x, int y, Filtr* filtr) {
	char flag = 0;

	if (x == 0) flag |= L_KRAWEDZ;
	if (y == 0) flag |= G_KRAWEDZ;
	if (x == this->n - BIT_ZNAKU) flag |= P_KRAWEDZ;
	if (y == this->m - BIT_ZNAKU) flag |= D_KRAWEDZ;

	Node* node = this->organizmy.first();
	if (node == nullptr) return ~flag;
	do {
		int dx = node->organizm->getX() - x;
		int dy = node->organizm->getY() - y;
		if (dx == 0 && dy == 0) continue;
		if (abs(dx) <= 1 && abs(dy) <= 1) {
			if (filtr != nullptr) {
				if (!filtr->sprawdz(node->organizm)) continue;
			}
			int i = dx + INDEX_POLA;
			int j = dy + INDEX_POLA;
			int n = j * WYMIARY_SIATKI + i;
			if (n == SRODEK_SIATKI) continue;
			else if (n > SRODEK_SIATKI) n -= INDEX_POLA;
			char neighbour = pow(2, n);
			flag = flag | neighbour;
		}

	} while ((node = node->next) != nullptr);
	return ~flag;
}

Swiat::Pole Swiat::ewaluujNeighbours(char n) {
	Swiat::Pole pole; pole.x = 0; pole.y = 0;
	if (n == 0) return pole;

	for (int i = 0; i < LICZBA_BITOW; i++) {
		if (((unsigned char)pow(2, i) & n) != 0) {
			if (i >= SRODEK_SIATKI) i++;
			pole.x = i % WYMIARY_SIATKI - INDEX_POLA;
			pole.y = (i - i % WYMIARY_SIATKI) / WYMIARY_SIATKI - INDEX_POLA;
			return pole;
		}
	}
	return pole;
}

Swiat::Pole Swiat::losoweSasiedniePole(int x, int y, Filtr* filtr) {
	char n = this->wolneSasiedniePola(x, y, filtr);
	int bity[LICZBA_BITOW];
	int j = 0;
	for (int i = 0; i < LICZBA_BITOW; i++) {
		char a = pow(2, i);
		if ((n & a) != 0)
			bity[j++] = i;
	}
	if (j == 0) return this->ewaluujNeighbours(0);
	return this->ewaluujNeighbours(pow(2, bity[rand() % j]));
}

void Swiat::calopalenie(Organizm* czlowiek) {
	int x = czlowiek->getX();
	int y = czlowiek->getY();
	Node* node = this->organizmy.first();
	if (node == nullptr) return;
	Node* next = nullptr;
	do {
		next = node->next;
		int dx = node->organizm->getX() - x;
		int dy = node->organizm->getY() - y;
		if (dx == 0 && dy == 0) continue;
		if (abs(dx) <= 1 && abs(dy) <= 1)
			this->usunOrganizm(node->organizm);
	} while ((node = next) != nullptr);
	this->czyUzytoCalopalenia = true;
}

void Swiat::serializuj(std::ofstream* s) {
	*s << "KLASA=" << "Swiat" << ";TURA=" << getTura() << ";N=" << n << ";M=" << m << ";CZYUZYTOCALOPALENIA=" << getczyUzytoCalopalenia() << ";";
	Node* node = this->organizmy.first();
	if (node == nullptr) return;
	do {
		node->organizm->serializuj(s);
	} while ((node = node->next) != nullptr);

	s->flush();
}
