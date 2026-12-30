
#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"

class Application {
private:
    BibliothequeMangas bibliotheque;

    void afficherMenu() const;

public:
    void lancer();
};

#endif
