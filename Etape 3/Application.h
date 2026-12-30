
#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

class Application {

private:
    // L'application possède une bibliothèque.
    Bibliotheque bibliotheque;

    // Afficher les différentes options du menu.
    void afficherMenu() const;

    // Ajouter un manga en demandant les informations.
    void ajouterManga();

    // Rechercher un manga.
    void rechercherManga();

    // Supprimer un manga.
    void supprimerManga();

public:
    // Lancer l'application.
    void lancer();
};

#endif
