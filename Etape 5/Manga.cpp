
#include "Manga.h"
#include <iostream>

using namespace std;

// Constructeur
Manga::Manga(int id, string titre, int chapitres, double score) {
    this->id = id;
    this->titre = titre;
    this->chapitres = chapitres;
    this->score = score;
}

// Getters
int Manga::getId() const {
    return id;
}

string Manga::getTitre() const {
    return titre;
}

int Manga::getChapitres() const {
    return chapitres;
}

double Manga::getScore() const {
    return score;
}

// Affichage
void Manga::afficher() const {
    cout << "ID : " << id << endl;
    cout << "Titre : " << titre << endl;

    if (chapitres == -1) {
        cout << "Chapitres : Inconnu" << endl;
    } else {
        cout << "Chapitres : " << chapitres << endl;
    }

    cout << "Score : " << score << endl;
    cout << "------------------------" << endl;
}
