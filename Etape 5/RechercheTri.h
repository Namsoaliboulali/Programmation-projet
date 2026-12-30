g++ main.cpp Manga.cpp RechercheTri.cpp -o etape5.exe -std=c++17
#ifndef RECHERCHETRI_H
#define RECHERCHETRI_H

#include "Manga.h"
#include <vector>
#include <string>

using namespace std;

class RechercheTri {
public:

    // Recherche par titre
    static void rechercherParTitre(
        const vector<Manga>& mangas,
        string titre
    );

    // Recherche par identifiant
    static void rechercherParID(
        const vector<Manga>& mangas,
        int id
    );

    // Tri par identifiant
    static void trierParID(vector<Manga>& mangas);

    // Tri par score décroissant
    static void trierParScore(vector<Manga>& mangas);

    // Tri par nombre de chapitres
    static void trierParChapitres(vector<Manga>& mangas);

    // Filtrage par score minimal
    static void filtrerParScore(
        const vector<Manga>& mangas,
        double scoreMinimal
    );

    // Afficher les cinq meilleurs mangas
    static void afficherTop5(
        const vector<Manga>& mangas
    );
};

#endif
