
#include "Bibliotheque.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <limits>
#include <cmath>
#include <nlohmann/json.hpp>

using namespace std;

using json = nlohmann::json;


// ------------------------------------------
// AJOUTER UN MANGA
// ------------------------------------------

bool Bibliotheque::ajouterManga(const Manga& manga) {

    // Vérifier si l'ID existe déjà.
    for (const Manga& element : mangas) {
        if (element.getId() == manga.getId()) {
            cout << "Erreur : cet ID existe deja." << endl;
            return false;
        }
    }

    mangas.push_back(manga);

    cout << "Manga ajoute avec succes." << endl;
    return true;
}


// ------------------------------------------
// SUPPRIMER UN MANGA
// ------------------------------------------

bool Bibliotheque::supprimerManga(int id) {

    for (auto it = mangas.begin(); it != mangas.end(); ++it) {

        if (it->getId() == id) {
            mangas.erase(it);

            cout << "Manga supprime." << endl;
            return true;
        }
    }

    cout << "Manga introuvable." << endl;
    return false;
}


// ------------------------------------------
// RECHERCHER UN MANGA PAR TITRE
// ------------------------------------------

const Manga* Bibliotheque::rechercherParTitre(
    const string& titre) const {

    for (const Manga& manga : mangas) {

        if (manga.getTitre() == titre) {
            return &manga;
        }
    }

    return nullptr;
}


// ------------------------------------------
// TRIER PAR SCORE DECROISSANT
// ------------------------------------------

void Bibliotheque::trierParScore() {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.getScore() > b.getScore();
        });
}


// ------------------------------------------
// TRIER PAR ID CROISSANT
// ------------------------------------------

void Bibliotheque::trierParId() {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.getId() < b.getId();
        });
}


// ------------------------------------------
// AFFICHER TOUS LES MANGAS
// ------------------------------------------

void Bibliotheque::afficherTous() const {

    if (mangas.empty()) {
        cout << "La bibliotheque est vide." << endl;
        return;
    }

    for (const Manga& manga : mangas) {
        manga.afficherInformations();
        cout << "------------------------" << endl;
    }
}


// ------------------------------------------
// CHARGER LES MANGAS DEPUIS JSON
// ------------------------------------------

bool Bibliotheque::chargerDepuisFichier(
    const string& nomFichier) {

    ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        cerr << "Impossible d'ouvrir le fichier JSON." << endl;
        return false;
    }

    json document;

    try {
        // Analyser le contenu JSON.
        document = json::parse(fichier);
    }
    catch (const json::exception& e) {
        cerr << "Erreur JSON : " << e.what() << endl;
        return false;
    }

    // Vérifier la structure générale.
    if (!document.is_object() ||
        !document.contains("data") ||
        !document["data"].is_array()) {

        cerr << "Structure JSON incorrecte." << endl;
        return false;
    }

    // Construire une collection temporaire.
    // Cela évite de perdre les anciennes données
    // si le fichier contient une erreur.
    vector<Manga> nouveauxMangas;

    int numero = 0;

    for (const auto& item : document["data"]) {

        numero++;

        try {
            // Vérifier que l'élément est un objet.
            if (!item.is_object()) {
                throw invalid_argument("Element non objet.");
            }

            // Vérifier l'identifiant.
            if (!item.contains("mal_id") ||
                !item["mal_id"].is_number_integer()) {
                throw invalid_argument("ID absent ou incorrect.");
            }

            long long idLu = item["mal_id"].get<long long>();

            if (idLu <= 0 ||
                idLu > numeric_limits<int>::max()) {
                throw invalid_argument("ID hors limites.");
            }

            int id = static_cast<int>(idLu);


            // Vérifier le titre.
            if (!item.contains("title") ||
                !item["title"].is_string()) {
                throw invalid_argument("Titre absent ou incorrect.");
            }

            string titre = item["title"].get<string>();

            if (titre.empty()) {
                throw invalid_argument("Titre vide.");
            }


            // Lire les chapitres.
            optional<int> chapitres = nullopt;

            if (item.contains("chapters") &&
                !item["chapters"].is_null()) {

                if (!item["chapters"].is_number_integer()) {
                    throw invalid_argument("Chapitres incorrects.");
                }

                long long valeur =
                    item["chapters"].get<long long>();

                if (valeur < 0 ||
                    valeur > numeric_limits<int>::max()) {
                    throw invalid_argument("Chapitres hors limites.");
                }

                chapitres = static_cast<int>(valeur);
            }


            // Vérifier le score.
            if (!item.contains("score") ||
                !item["score"].is_number()) {
                throw invalid_argument("Score absent ou incorrect.");
            }

            double score = item["score"].get<double>();

            if (!isfinite(score) || score < 0 || score > 10) {
                throw invalid_argument("Score hors limites.");
            }


            // Créer l'objet Manga.
            Manga manga(id, titre, chapitres, score);

            // Vérifier les doublons d'identifiants.
            bool existe = false;

            for (const Manga& element : nouveauxMangas) {
                if (element.getId() == id) {
                    existe = true;
                    break;
                }
            }

            if (existe) {
                cout << "Manga " << numero
                     << " ignore : ID en double." << endl;
            }
            else {
                nouveauxMangas.push_back(manga);
            }

        }
        catch (const exception& e) {
            // Ignorer cet élément et continuer le chargement.
            cout << "Manga " << numero
                 << " ignore : " << e.what() << endl;
        }
    }

    // Remplacer la collection par les mangas valides.
    mangas = move(nouveauxMangas);

    cout << "\nChargement termine : "
         << mangas.size() << " manga(s) valide(s)." << endl;

    return true;
}


// ------------------------------------------
// NOMBRE DE MANGAS
// ------------------------------------------

size_t Bibliotheque::getNombreMangas() const {
    return mangas.size();
}
