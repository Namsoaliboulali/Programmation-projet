
#include "Manga.h"

// Constructeur
Manga::Manga()
    : id(0),
      titre(""),
      titreOriginal(""),
      chapitres(-1),
      score(0.0),
      synopsis(""),
      auteur(""),
      date(""),
      statut("") {
}

// GETTERS

int Manga::getId() const {
    return id;
}

string Manga::getTitre() const {
    return titre;
}

string Manga::getTitreOriginal() const {
    return titreOriginal;
}

int Manga::getChapitres() const {
    return chapitres;
}

double Manga::getScore() const {
    return score;
}

string Manga::getSynopsis() const {
    return synopsis;
}

string Manga::getAuteur() const {
    return auteur;
}

string Manga::getDate() const {
    return date;
}

string Manga::getStatut() const {
    return statut;
}

vector<string> Manga::getTitresAlternatifs() const {
    return titresAlternatifs;
}

vector<string> Manga::getGenres() const {
    return genres;
}

Media Manga::getMedia() const {
    return media;
}

vector<Character> Manga::getCharacters() const {
    return characters;
}

// SETTERS

void Manga::setId(int valeur) {
    id = valeur;
}

void Manga::setTitre(string valeur) {
    titre = valeur;
}

void Manga::setTitreOriginal(string valeur) {
    titreOriginal = valeur;
}

void Manga::setChapitres(int valeur) {
    chapitres = valeur;
}

void Manga::setScore(double valeur) {
    score = valeur;
}

void Manga::setSynopsis(string valeur) {
    synopsis = valeur;
}

void Manga::setAuteur(string valeur) {
    auteur = valeur;
}

void Manga::setDate(string valeur) {
    date = valeur;
}

void Manga::setStatut(string valeur) {
    statut = valeur;
}

void Manga::setTitresAlternatifs(vector<string> valeurs) {
    titresAlternatifs = valeurs;
}

void Manga::setGenres(vector<string> valeurs) {
    genres = valeurs;
}

void Manga::setMedia(Media valeur) {
    media = valeur;
}

void Manga::setCharacters(vector<Character> valeurs) {
    characters = valeurs;
}
