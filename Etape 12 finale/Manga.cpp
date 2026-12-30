#include "Manga.h"

int Manga::getId() const { return id; }
const std::string& Manga::getTitre() const { return titre; }
const std::string& Manga::getTitreOriginal() const { return titreOriginal; }
int Manga::getChapitres() const { return chapitres; }
double Manga::getScore() const { return score; }
const std::string& Manga::getSynopsis() const { return synopsis; }
const std::string& Manga::getAuteur() const { return auteur; }
const std::string& Manga::getDate() const { return date; }
const std::string& Manga::getStatut() const { return statut; }
const std::vector<std::string>& Manga::getTitresAlternatifs() const { return titresAlternatifs; }
const std::vector<std::string>& Manga::getGenres() const { return genres; }
const Media& Manga::getMedia() const { return media; }
Media& Manga::getMediaMutable() { return media; }
const std::vector<Character>& Manga::getCharacters() const { return characters; }
std::vector<Character>& Manga::getCharactersMutable() { return characters; }

void Manga::setId(int valeur) { id = valeur; }
void Manga::setTitre(const std::string& valeur) { titre = valeur; }
void Manga::setTitreOriginal(const std::string& valeur) { titreOriginal = valeur; }
void Manga::setChapitres(int valeur) { chapitres = valeur; }
void Manga::setScore(double valeur) { score = valeur; }
void Manga::setSynopsis(const std::string& valeur) { synopsis = valeur; }
void Manga::setAuteur(const std::string& valeur) { auteur = valeur; }
void Manga::setDate(const std::string& valeur) { date = valeur; }
void Manga::setStatut(const std::string& valeur) { statut = valeur; }
void Manga::setTitresAlternatifs(const std::vector<std::string>& valeurs) { titresAlternatifs = valeurs; }
void Manga::setGenres(const std::vector<std::string>& valeurs) { genres = valeurs; }
void Manga::setMedia(const Media& valeur) { media = valeur; }
void Manga::setCharacters(const std::vector<Character>& valeurs) { characters = valeurs; }
