#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Manga.h"
#include <vector>
#include <string>

class BibliothequeMangas {
private:
    std::vector<Manga> mangas;

public:
    bool chargerDepuisFichier(const std::string& chemin);
    bool sauvegarderVersFichier(const std::string& chemin) const;

    bool existeId(int id) const;
    bool ajouterManga(const Manga& manga);
    bool modifierManga(int id, const Manga& nouveauManga);
    bool supprimer(int id);

    bool ajouterPersonnage(int mangaId, const Character& character);
    bool modifierPersonnage(int mangaId, int persoId, const Character& nouveauPerso);
    bool supprimerPersonnage(int mangaId, int persoId);

    void afficherTous() const;
    void afficherResumeListe(const std::vector<const Manga*>& liste) const;
    void afficherDetails(const Manga& manga) const;
    void afficherTop(int n = 5) const;

    const Manga* trouverParId(int id) const;
    Manga* trouverParIdMutable(int id);
    void rechercher(int id) const;
    void rechercherParTitre(const std::string& motif) const;
    void rechercherPersonnageGlobal(const std::string& motif) const;
    void filtrer(double scoreMin, const std::string& genre) const;

    void trierParId();
    void trierParScore();
    void trierParChapitres();

    const std::vector<Manga>& getMangas() const;
};

#endif
