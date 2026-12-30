
#include "Bibliotheque.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Lire un texte facultatif
static string lireTexte(const json& objet, const string& cle) {
    if (objet.contains(cle) && objet[cle].is_string()) {
        return objet[cle].get<string>();
    }
    return "";
}

// Lire un entier facultatif
static int lireEntier(const json& objet, const string& cle) {
    if (objet.contains(cle) &&
        objet[cle].is_number_integer()) {
        return objet[cle].get<int>();
    }
    return -1;
}

// Lire un nombre decimal facultatif
static double lireScore(const json& objet) {
    if (objet.contains("score") &&
        objet["score"].is_number()) {
        return objet["score"].get<double>();
    }
    return 0.0;
}

// Lire un tableau de textes
static vector<string> lireListeTextes(
    const json& objet,
    const string& cle
) {
    vector<string> resultat;

    if (objet.contains(cle) && objet[cle].is_array()) {
        for (const auto& element : objet[cle]) {
            if (element.is_string()) {
                resultat.push_back(element.get<string>());
            }
        }
    }

    return resultat;
}

// Convertir un objet JSON en Manga
static Manga convertirManga(const json& item) {

    Manga manga;

    // Informations principales
    manga.setId(lireEntier(item, "mal_id"));
    manga.setTitre(lireTexte(item, "title"));
    manga.setTitreOriginal(lireTexte(item, "title_original"));

    manga.setChapitres(lireEntier(item, "chapters"));
    manga.setScore(lireScore(item));

    // Informations complementaires
    manga.setSynopsis(lireTexte(item, "synopsis"));
    manga.setAuteur(lireTexte(item, "author"));
    manga.setDate(lireTexte(item, "date"));
    manga.setStatut(lireTexte(item, "status"));

    // Titres alternatifs
    manga.setTitresAlternatifs(
        lireListeTextes(item, "alternative_titles")
    );

    // Genres
    manga.setGenres(
        lireListeTextes(item, "genres")
    );

    // Objet Media
    Media media;

    if (item.contains("media") && item["media"].is_object()) {
        const auto& m = item["media"];

        media.cover = lireTexte(m, "cover");
        media.trailer = lireTexte(m, "trailer");
        media.audio = lireTexte(m, "audio");
    }

    manga.setMedia(media);

    // Tableau Characters
    vector<Character> personnages;

    if (item.contains("characters") &&
        item["characters"].is_array()) {

        for (const auto& element : item["characters"]) {

            if (!element.is_object()) {
                continue;
            }

            Character personnage;

            personnage.name = lireTexte(element, "name");
            personnage.role = lireTexte(element, "role");
            personnage.description =
                lireTexte(element, "description");

            personnages.push_back(personnage);
        }
    }

    manga.setCharacters(personnages);

    return manga;
}

// Charger le fichier JSON
bool BibliothequeMangas::chargerDepuisFichier(
    const string& chemin
) {
    ifstream fichier(chemin);

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir "
             << chemin << endl;
        return false;
    }

    try {
        json donnees;
        fichier >> donnees;

        if (!donnees.is_object() ||
            !donnees.contains("data") ||
            !donnees["data"].is_array()) {

            cerr << "Structure JSON invalide." << endl;
            return false;
        }

        mangas.clear();

        for (const auto& item : donnees["data"]) {

            if (!item.is_object()) {
                continue;
            }

            // L'identifiant et le titre sont obligatoires
            if (!item.contains("mal_id") ||
                !item["mal_id"].is_number_integer() ||
                !item.contains("title") ||
                !item["title"].is_string()) {
                continue;
            }

            mangas.push_back(convertirManga(item));
        }

        cout << mangas.size()
             << " manga(s) charge(s)." << endl;

        return true;
    }
    catch (const json::exception& erreur) {
        cerr << "Erreur JSON : "
             << erreur.what() << endl;
        return false;
    }
}

// Afficher tous les mangas
void BibliothequeMangas::afficherTous() const {

    if (mangas.empty()) {
        cout << "La bibliotheque est vide." << endl;
        return;
    }

    for (const Manga& manga : mangas) {

        cout << "\n-----------------------------" << endl;
        cout << "ID : " << manga.getId() << endl;
        cout << "Titre : " << manga.getTitre() << endl;

        cout << "Chapitres : ";
        if (manga.getChapitres() == -1) {
            cout << "Inconnu" << endl;
        } else {
            cout << manga.getChapitres() << endl;
        }

        cout << "Score : " << manga.getScore() << endl;
        cout << "Auteur : " << manga.getAuteur() << endl;
        cout << "Statut : " << manga.getStatut() << endl;
    }
}

// Afficher les details complets
void BibliothequeMangas::afficherDetails(
    const Manga& manga
) const {

    cout << "\n========== DETAILS DU MANGA ==========" << endl;

    cout << "ID : " << manga.getId() << endl;
    cout << "Titre : " << manga.getTitre() << endl;
    cout << "Titre original : " << manga.getTitreOriginal() << endl;

    cout << "Chapitres : ";
    if (manga.getChapitres() == -1) {
        cout << "Inconnu" << endl;
    } else {
        cout << manga.getChapitres() << endl;
    }

    cout << "Score : " << manga.getScore() << endl;
    cout << "Auteur : " << manga.getAuteur() << endl;
    cout << "Date : " << manga.getDate() << endl;
    cout << "Statut : " << manga.getStatut() << endl;

    cout << "\nSynopsis : " << manga.getSynopsis() << endl;

    cout << "\nTitres alternatifs :" << endl;
    for (const string& titre : manga.getTitresAlternatifs()) {
        cout << "- " << titre << endl;
    }

    cout << "\nGenres :" << endl;
    for (const string& genre : manga.getGenres()) {
        cout << "- " << genre << endl;
    }

    Media media = manga.getMedia();

    cout << "\nMedia :" << endl;
    cout << "Couverture : " << media.cover << endl;
    cout << "Bande-annonce : " << media.trailer << endl;
    cout << "Audio : " << media.audio << endl;

    cout << "\nPersonnages :" << endl;

    for (const Character& personnage : manga.getCharacters()) {
        cout << "- Nom : " << personnage.name << endl;
        cout << "  Role : " << personnage.role << endl;
        cout << "  Description : "
             << personnage.description << endl;
    }

    cout << "======================================" << endl;
}

// Rechercher un manga par ID
void BibliothequeMangas::rechercher(int id) const {

    for (const Manga& manga : mangas) {
        if (manga.getId() == id) {
            afficherDetails(manga);
            return;
        }
    }

    cout << "Manga introuvable." << endl;
}

// Supprimer un manga par ID
void BibliothequeMangas::supprimer(int id) {

    auto position = remove_if(
        mangas.begin(),
        mangas.end(),
        [id](const Manga& manga) {
            return manga.getId() == id;
        }
    );

    if (position != mangas.end()) {
        mangas.erase(position, mangas.end());
        cout << "Manga supprime de la memoire." << endl;
    } else {
        cout << "Manga introuvable." << endl;
    }
}

// Trier par ID croissant
void BibliothequeMangas::trierParId() {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.getId() < b.getId();
        }
    );
}

// Trier par score decroissant
void BibliothequeMangas::trierParScore() {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.getScore() > b.getScore();
        }
    );
}

// Retourner la collection
const vector<Manga>& BibliothequeMangas::getMangas() const {
    return mangas;
}
