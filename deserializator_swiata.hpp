#ifndef DESERIALIZATOR_HPP
#define DESERIALIZATOR_HPP

#include "headers/serializacja.hpp"
#include "headers/swiat.hpp"
#include "headers/interfejs.hpp"
#include "headers/wilk.hpp"
#include "headers/owca.hpp"
#include "headers/zolw.hpp"
#include "headers/antylopa.hpp"
#include "headers/lis.hpp"
#include "headers/trawa.hpp"
#include "headers/guarana.hpp"
#include "headers/mlecz.hpp"
#include "headers/wilcze_jagody.hpp"
#include "headers/barszcz_sosnowskiego.hpp"
#include "headers/czlowiek.hpp"

class DeserializatorSwiata : public Deserializator {
private:
	Swiat* swiat;
public:
	DeserializatorSwiata(Swiat* swiat);
	virtual void deserializuj(std::ifstream* s) override;
};
#endif 
