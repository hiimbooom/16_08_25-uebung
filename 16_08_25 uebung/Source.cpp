#include <stdio.h>
#include <iostream>
using namespace std;


class student {
private:
	string name;
	int plz;

public:
	//Konstruktor
	student(string n, int p) : name(n), plz(p) {}

	//Setter und Getter
	void setName(string n) { name = n; }
	string getName() { return name; }
	void setPLZ(int p) { plz = p; }
	int getPLZ() { return plz; }

	void inCSVspeichern(ofstream& file) const {
		file << name << ";" << plz << '\n';
	}
};


int eingabe;

int main() {
	while (1) {
		cout << "1. Person hinzufügen, 2. Daten ändern, 3. Daten auslesen\n";
		cin >> eingabe;
		if (eingabe == 1) {
			//Person hinzufügen
			cout << "Person hinzufügen\n";
		}
		if (eingabe == 2) {
			//Daten ändern
			cout << "Daten ändern\n";
		}
		if (eingabe == 3) {
			//Daten auslesen
			cout << "Daten auslesen\n";
		}
		if (eingabe != 1 && eingabe != 2 && eingabe != 3) {
			cout << "Falsche Eingabe, bitte Eingabe wiederholen\n";
		}
	}//endofwhile
}//endofmain