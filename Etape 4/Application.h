
#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

class Application {

private:

    // Objet qui contient et gere les mangas.
    Bibliotheque bibliotheque;

    // Afficher le menu principal.
    void afficherMenu() const;

    // Executer le choix de l'utilisateur.
    void traiterChoix(int choix);

    // Sous-menus.
    void menuRecherche();
    void menuTri();
    void menuGestion();
    void menuParametres();

    // Fonctionnalites.
    void afficherTop5();
    void afficherDetails();
    void ajouterManga();
    void modifierManga();
    void supprimerManga();

public:

    // Demarrer l'application.
    void lancer();
};

#endif
