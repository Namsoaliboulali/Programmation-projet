
#ifndef MANGA_H
#define MANGA_H

#include <string>
using namespace std;

class Manga {
private:
    int id;
    string titre;
    int chapitres;
    double score;

public:
    // Constructeur
    Manga(int id, string titre, int chapitres, double score);

    // Getters : récupérer les informations
    int getId() const;
    string getTitre() const;
    int getChapitres() const;
    double getScore() const;

    // Afficher les informations d'un manga
    void afficher() const;
};

#endif
