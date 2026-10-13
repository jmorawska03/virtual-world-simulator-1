#include "../headers/interfejs.hpp"
#include "../stale.hpp"

Interfejs::Interfejs(unsigned int width) : WIDTH(width < this->MIN_WIDTH ? this->MIN_WIDTH : width) {
	for (unsigned int i = 0; i < this->MAX_LOG_LINES; i++) {
		this->log[i] = new char[this->WIDTH + BIT_ZNAKU];
		for (unsigned int j = 0; j < this->WIDTH; j++) {
			this->log[i][j] = ' ';
		}
		this->log[i][this->WIDTH] = '\0';
	}
}

Interfejs::~Interfejs() {
	for (int i = 0; i < this->MAX_LOG_LINES; i++) {
		delete[] this->log[i];
	}
}

void Interfejs::fill(char* str) {
	int i = 0;
	while (str[i] != '\0')
		i++;

	while (i < this->WIDTH) {
		str[i] = this->TLO;
		i++;
	}
	str[this->WIDTH] = '\0';
}

void Interfejs::pushLog(const char* msg) {
	char* buf = new char[this->WIDTH + BIT_ZNAKU];

	int i = 0;
	while (i < this->WIDTH) {
		if (msg[i] == '\0') {
			while (i < this->WIDTH) {
				buf[i] = ' ';
				i++;
			}
			continue;
		}
		buf[i] = msg[i];
		i++;
	}
	buf[i] = '\0';
	for (i = this->MAX_LOG_LINES - DWA_WIERSZE; i >= 0; i--)
		strcpy(this->log[i + 1], this->log[i]);

	strcpy(this->log[0], buf);
	delete[] buf;
}

void Interfejs::header(int turn) {
	char* buf = new char[this->WIDTH + BIT_ZNAKU];
	sprintf(buf, "%c %s %c %s %c TURA: %d ", this->TLO, this->NAME, this->TLO, this->INDEKS, this->TLO, turn);
	this->fill(buf);
	std::cout << buf << std::endl;
	delete[] buf;
}

void Interfejs::footer() {
	char* buf = new char[this->WIDTH + BIT_ZNAKU];
	sprintf(buf, " %c LOG %c", this->TLO, this->TLO);
	this->fill(buf);
	std::cout << buf << std::endl;
	for (int i = 0; i < this->MAX_LOG_LINES; i++)
		std::cout << log[i] << std::endl;
	delete[] buf;
}
