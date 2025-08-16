#include <iostream>
#include <fstream>
#include <limits>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int plz;

public:
    Student() : name(""), plz(0) {}                   // Default-Konstruktor
    Student(string n, int p) : name(n), plz(p) {}     // Konstruktor

    // Setter & Getter
    void setName(const string& n) { name = n; }
    void setPLZ(int p) { plz = p; }
    string getName() const { return name; }
    int getPLZ() const { return plz; }

    // CSV-Speichern
    // Debugging: bei Fehler prüfen -> Dateiname/Pfad, Schreibrechte, is_open()/fail(),
    // mit cout/cerr Zwischenstände ausgeben.
    void inCSVspeichern(const string& filename) const {
        ofstream file(filename, ios::app);  // anhaengen, nicht überschreiben
        if (!file.is_open()) {
            cerr << "Fehler: Datei konnte nicht geöffnet werden!\n";
            return;
        }
        file << name << ";" << plz << '\n';
        if (!file) cerr << "Fehler: Schreiben fehlgeschlagen.\n";
        else cout << "Daten gespeichert in " << filename << '\n';
    }

    bool istGueltig() const { return !name.empty() && plz > 0; }
};

int main() {
    Student s;            // wir verwalten genau EINEN Studenten
    bool hatStudent = false;
    int eingabe;

    while (true) {
        cout << "\nMenue: 1=Hinzufuegen  2=Aendern  3=Auslesen  0=Beenden\n> ";
        if (!(cin >> eingabe)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Bitte eine Zahl eingeben.\n";
            continue;
        }

        if (eingabe == 0) {
            cout << "Programm beendet.\n";
            break;
        }
        else if (eingabe == 1) {
            // Person hinzufügen
            string name; int plz;
            cout << "Name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Rest der Zeile verwerfen
            getline(cin, name);
            cout << "PLZ (int): ";
            while (!(cin >> plz)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Bitte eine gueltige Zahl fuer die PLZ: ";
            }
            s = Student(name, plz);
            hatStudent = s.istGueltig();
            if (hatStudent) s.inCSVspeichern("student.csv");
        }
        else if (eingabe == 2) {
            // Daten ändern
            if (!hatStudent) { cout << "Noch kein Student vorhanden.\n"; continue; }
            cout << "Was moechtest du aendern? 1=Name  2=PLZ  3=Beides\n> ";
            int wahl;
            if (!(cin >> wahl)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ungueltige Eingabe.\n";
                continue;
            }
            if (wahl == 1 || wahl == 3) {
                string neu;
                cout << "Neuer Name: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, neu);
                s.setName(neu);
            }
            if (wahl == 2 || wahl == 3) {
                int neuPLZ;
                cout << "Neue PLZ: ";
                while (!(cin >> neuPLZ)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Bitte Zahl fuer die PLZ: ";
                }
                s.setPLZ(neuPLZ);
            }
            cout << "Daten geaendert.\n";
        }
        else if (eingabe == 3) {
            // Daten auslesen
            if (!hatStudent) { cout << "Noch kein Student vorhanden.\n"; continue; }
            cout << "Aktueller Student:\n";
            cout << "Name: " << s.getName() << "\n";
            cout << "PLZ : " << s.getPLZ() << "\n";
        }
        else {
            cout << "Falsche Eingabe, bitte 0-3 waehlen.\n";
        }
    }
    return 0;
}