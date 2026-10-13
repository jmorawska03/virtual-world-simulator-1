#include "../headers/mlecz.hpp"
#include "../stale.hpp"

Mlecz::Mlecz(Swiat* swiat, int x, int y) : Roslina(swiat, MLECZ_SYMBOL, MLECZ_ID, MLECZ_SILA, x, y) {}

Organizm* Mlecz::stworzKopie() {
	return new Mlecz(*this);
}

const char* Mlecz::getNazwa() {
	return this->NAZWA;
}

void Mlecz::akcja() {
	for (int i = 0; i < LICZBA_ROZPRZESTRZENIEN_TURA; i++)
		Roslina::akcja();

}
