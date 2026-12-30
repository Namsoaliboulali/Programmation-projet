
#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Manga.h"
#include <vector>
#include <string>

using namespace std;

class BibliothequeMangas {
private:
    vector<Manga> mangas;

public:
    // Charger les mangas depuis le fichier JSON
    bool chargerDepuisFichier(const string& chemin);

    // Afficher tous les mangas
    void afficherTous() const;

    // Afficher les details d'un manga
    void afficherDetails(const Manga& manga) const;

    // Rechercher un manga par ID
    void rechercher(int id) const;

    // Supprimer un manga par ID
    void supprimer(int id);

    // Trier les mangas
    void trierParId();
    void trierParScore();

    // Acceder a la collection
    const vector<Manga>& getMangas() const;
};

#endif
