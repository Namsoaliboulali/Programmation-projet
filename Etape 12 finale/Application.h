#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include <string>

class Application {
private:
    BibliothequeMangas bibliotheque;
    std::string fichierJson = "mangas.json";
    int volumeGlobal = 70;
    bool modeCompact = false;

    void effacerEcran() const;
    void afficherMenu() const;
    void menuRecherche() const;
    void menuTri();
    void menuDetailsEtMedias();
    void menuAudio(int mangaId);
    void menuCrud();
    void menuParametres();

public:
    void lancer();
};

#endif
