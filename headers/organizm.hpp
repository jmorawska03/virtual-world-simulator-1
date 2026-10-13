#ifndef ORGANIZM_HPP
#define ORGANIZM_HPP

#include "serializacja.hpp"

class Swiat;

class Organizm : public Serializowalny {
protected:
	int sila, inicjatywa, x, y;
	Swiat* swiat;
	bool wylaczonyZTury;

public:
	const unsigned int ID;
	const char SYMBOL;

	Organizm(Swiat* swiat, char symbol, unsigned int id, int sila, int inicjatywa, int x, int y);
	virtual void akcja() = 0;
	virtual void kolizja(Organizm* organizm, int poprzedniX, int poprzedniY) = 0;
	virtual const char* getNazwa() = 0;
	virtual Organizm* stworzKopie() = 0;
	virtual bool sprobujUcieczki();
	virtual bool czyOdbilAtak(Organizm* organizm);
	virtual void serializuj(std::ofstream* s) final;
	virtual void serializujS(std::ofstream* s);
	void rysowanie(char** ekran);
	void wlacz();
	bool czyWylaczony();
	int getSila();
	int getInicjatywa();
	int getX();
	int getY();
	bool getWylaczonyzTury();
	void setSila(int sila);
	void setX(int x);
	void setY(int y);
	void setWylaczonyzTury(bool wylaczonyZTury);

	friend class DeserializatorSwiata;
};

#include "swiat.hpp"

#endif 
