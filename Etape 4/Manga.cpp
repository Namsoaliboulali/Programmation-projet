
#include "Manga.h"

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

using namespace std;

// Constructeur
Manga::Manga(int id, const string& titre,
             optional<int> chapitres, double score)
    : id(id), titre(titre),
      chapitres(chapitres), score(score) {

    // Vérifier la validité des informations.
    if (id <= 0 || titre.empty() ||
        (chapitres.has_value() && chapitres.value() < 0) ||
        !isfinite(score) || score < 0 || score > 10) {
        throw invalid_argument("Informations du manga invalides.");
    }
}


// Getter de l'identifiant
int Manga::getId() const {
    return id;
}


// Getter du titre
const string& Manga::getTitre() const {
    return titre;
}


// Getter du nombre de chapitres
optional<int> Manga::getChapitres() const {
    return chapitres;
}


// Getter du score
double Manga::getScore() const {
    return score;
}


// Modifier le titre
void Manga::setTitre(const string& nouveauTitre) {
    if (!nouveauTitre.empty()) {
        titre = nouveauTitre;
    }
}


// Modifier le nombre de chapitres
bool Manga::setChapitres(optional<int> nouveauxChapitres) {

    if (nouveauxChapitres.has_value() &&
        nouveauxChapitres.value() < 0) {
        return false;
    }

    chapitres = nouveauxChapitres;
    return true;
}


// Modifier le score
bool Manga::setScore(double nouveauScore) {

    if (!isfinite(nouveauScore) ||
        nouveauScore < 0 || nouveauScore > 10) {
        return false;
    }

    score = nouveauScore;
    return true;
}


// Afficher les informations d'un manga
void Manga::afficherInformations() const {

    cout << "\nID : " << id << endl;
    cout << "Titre : " << titre << endl;

    cout << "Chapitres : ";

    if (chapitres.has_value()) {
        cout << chapitres.value() << endl;
    }
    else {
        cout << "Inconnu" << endl;
    }

    cout << "Score : "
         << fixed << setprecision(2)
         << score << endl;
}
