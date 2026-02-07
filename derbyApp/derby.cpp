#define _USE_MATH_DEFINES
#include <cmath>
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int HORSES_COUNT = 9;
const int DERBIES_COUNT = 5;
const int MIN_STEPS = 1;
const int MAX_STEPS = 5;
const string HORSES_FILE = "horses.csv";
const string DERBIES_FILE = "derbies.csv";
const bool WAIT_FOR_SPACE_KEY = true;

struct Horse {
    string name;
    int number;
    int location = 0;

    void run() {
        location += rand() % 5;
    }
};

struct Derby {
    string name;
    int trackLength;
    Horse horses[HORSES_COUNT];
    int winningLine = 0;
    int winningStartLine = 0; // Index de la ligne de départ du cheval gagnant

    string getWinner() const {
        if (winningLine == 0) {
            return "Course non complétée";
        }
        return horses[winningStartLine].name;
    }
};

vector<Horse> loadHorsesFromCSV(const string& filename) {
    vector<Horse> horses;
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name;
        int number;
        getline(ss, name, ',');
        ss >> number;
        horses.push_back({ name, number });
    }
    return horses;
}

vector<Derby> loadDerbiesFromCSV(const string& filename, const vector<Horse>& horses) {
    vector<Derby> derbies;
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name;
        int trackLength;
        getline(ss, name, ',');
        ss >> trackLength;
        Derby derby = { name, trackLength };
        for (int i = 0; i < HORSES_COUNT; ++i) {
            derby.horses[i] = horses[i];
        }
        derbies.push_back(derby);
    }
    return derbies;
}

void waitForSpaceKey() {
    char input = 0;
    while (input != 32 && WAIT_FOR_SPACE_KEY) {
        input = _getch();
    }
}

void displayDerby(const Derby& derby, int derbyIndex) {
    cout << "******************************************************************" << endl;
    cout << "       " << derbyIndex + 1 << "/" << DERBIES_COUNT << "   " << derby.name << " - " << derby.trackLength << "km          " << endl;
    cout << "******************************************************************" << endl;

    for (int i = 0; i < HORSES_COUNT; ++i) {
        const Horse& horse = derby.horses[i];
        cout << setw(2) << i + 1 << "-" << setw(15) << left << horse.name;
        cout << "\t" << " : ";
        cout << string(horse.location, '-') << "[" << horse.number << "]";
        cout << setw(derby.trackLength - horse.location) << "" << "|";

        cout << endl;
    }
    cout << endl;
}

void runDerby(Derby& derby, int derbyIndex) {
    while (derby.winningLine == 0) {
        system("cls");
        displayDerby(derby, derbyIndex);

        for (int i = 0; i < HORSES_COUNT; ++i) {
            derby.horses[i].run();
            if (derby.horses[i].location > derby.trackLength + 1 && derby.winningLine == 0) {
                derby.winningLine = derby.horses[i].number;
                derby.winningStartLine = i;
            }
        }

        if (derby.winningLine == 0) {
            this_thread::sleep_for(chrono::milliseconds(100));
        }
    }
    cout << "Le cheval " << derby.getWinner() << " (#" << derby.winningLine << ") a gagné la course en partant de la ligne de course #" << derby.winningStartLine + 1 << " !" << endl;
}

void theShawiDerby() {
    srand(static_cast<unsigned>(time(0)));

    vector<Horse> horses = loadHorsesFromCSV(HORSES_FILE);
    vector<Derby> derbies = loadDerbiesFromCSV(DERBIES_FILE, horses);

    cout << "*************************************************************" << endl;
    cout << "*             Championnat du monde de Derby                 *" << endl;
    cout << "*************************************************************" << endl;
    cout << "*       Appuyez sur ESPACE pour lancer la saison...         *" << endl;
    cout << "*************************************************************" << endl;
    waitForSpaceKey();
    system("cls");

    for (size_t i = 0; i < derbies.size() && i < DERBIES_COUNT; ++i) {
        runDerby(derbies[i], i);
        if (WAIT_FOR_SPACE_KEY && i != derbies.size() - 1 && i != DERBIES_COUNT - 1) {
            cout << "Appuyez sur ESPACE pour lancer le " << derbies[i].name << endl;
            waitForSpaceKey();
            system("cls");
        }
    }

    cout << "*************************************************************" << endl;
    cout << "*     Championnat du monde de Derby - Liste des gagnants    *" << endl;
    cout << "*************************************************************" << endl;

    for (size_t i = 0; i < DERBIES_COUNT; ++i) {
        cout << "Derby #" << i + 1 << " : " << setw(40) << left << derbies[i].name
            << " - " << setw(2) << derbies[i].trackLength << "km"
            << setw(20) << right << "Gagnant : " << setw(15) << left << derbies[i].getWinner()
            << " (#" << derbies[i].winningLine << ")" << endl;
    }
}

int main() {
    setlocale(LC_ALL, "");
    theShawiDerby();
    return 0;
}
