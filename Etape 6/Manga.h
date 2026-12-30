
#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>

using namespace std;

// Objet contenant les chemins multimedia
struct Media {
    string cover = "";
    string trailer = "";
    string audio = "";
};

// Informations sur un personnage
struct Character {
    string name = "";
    string role = "";
    string description = "";
};

// Modele principal
class Manga {
private:
    int id;
    string titre;
    string titreOriginal;
    vector<string> titresAlternatifs;

    int chapitres;
    double score;

    string synopsis;
    vector<string> genres;
    string auteur;
    string date;
    string statut;

    Media media;
    vector<Character> characters;

public:
    Manga();

    // Getters
    int getId() const;
    string getTitre() const;
    string getTitreOriginal() const;
    int getChapitres() const;
    double getScore() const;

    string getSynopsis() const;
    string getAuteur() const;
    string getDate() const;
    string getStatut() const;

    vector<string> getTitresAlternatifs() const;
    vector<string> getGenres() const;

    Media getMedia() const;
    vector<Character> getCharacters() const;

    // Setters
    void setId(int valeur);
    void setTitre(string valeur);
    void setTitreOriginal(string valeur);
    void setChapitres(int valeur);
    void setScore(double valeur);

    void setSynopsis(string valeur);
    void setAuteur(string valeur);
    void setDate(string valeur);
    void setStatut(string valeur);

    void setTitresAlternatifs(vector<string> valeurs);
    void setGenres(vector<string> valeurs);

    void setMedia(Media valeur);
    void setCharacters(vector<Character> valeurs);
};

#endif
