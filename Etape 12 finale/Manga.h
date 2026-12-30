#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>

// Objet contenant les chemins multimedia et parametres audio
struct Media {
    std::string cover;
    std::string trailer;
    std::string audio;
    bool audioEnabled = true;
    int audioVolume = 70;
};

// Structure integree pour un personnage (sans fichier Personnage.h/.cpp separe)
struct Character {
    int id = 0;
    std::string name;
    int age = -1; // -1 si inconnu
    std::string role;
    std::string description;
    std::vector<std::string> abilities;
    std::string image;
};

class Manga {
private:
    int id = 0;
    std::string titre;
    std::string titreOriginal;
    std::vector<std::string> titresAlternatifs;

    int chapitres = -1;
    double score = 0.0;

    std::string synopsis;
    std::vector<std::string> genres;
    std::string auteur;
    std::string date;
    std::string statut;

    Media media;
    std::vector<Character> characters;

public:
    Manga() = default;

    int getId() const;
    const std::string& getTitre() const;
    const std::string& getTitreOriginal() const;
    int getChapitres() const;
    double getScore() const;
    const std::string& getSynopsis() const;
    const std::string& getAuteur() const;
    const std::string& getDate() const;
    const std::string& getStatut() const;
    const std::vector<std::string>& getTitresAlternatifs() const;
    const std::vector<std::string>& getGenres() const;
    const Media& getMedia() const;
    Media& getMediaMutable();
    const std::vector<Character>& getCharacters() const;
    std::vector<Character>& getCharactersMutable();

    void setId(int valeur);
    void setTitre(const std::string& valeur);
    void setTitreOriginal(const std::string& valeur);
    void setChapitres(int valeur);
    void setScore(double valeur);
    void setSynopsis(const std::string& valeur);
    void setAuteur(const std::string& valeur);
    void setDate(const std::string& valeur);
    void setStatut(const std::string& valeur);
    void setTitresAlternatifs(const std::vector<std::string>& valeurs);
    void setGenres(const std::vector<std::string>& valeurs);
    void setMedia(const Media& valeur);
    void setCharacters(const std::vector<Character>& valeurs);
};

#endif
