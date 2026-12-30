
#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Manga.h"

#include <vector>
#include <string>

using namespace std;

class Bibliotheque {

private:
    // Collection de mangas.
    vector<Manga> mangas;

public:
    // Ajouter un manga.
    bool ajouterManga(const Manga& manga);

    // Supprimer un manga à partir de son ID.
    bool supprimerManga(int id);

    // Rechercher un manga par son titre.
    const Manga* rechercherParTitre(const string& titre) const;

    // Trier les mangas par score décroissant.
    void trierParScore();

    // Trier les mangas par ID croissant.
    void trierParId();

    // Afficher tous les mangas.
    void afficherTous() const;

    // Charger les mangas depuis un fichier JSON.
    bool chargerDepuisFichier(const string& nomFichier);

    // Obtenir le nombre de mangas.
    size_t getNombreMangas() const;
};

#endif
