
#include <iostream>       // Pour afficher et lire des informations
#include <fstream>        // Pour ouvrir et lire un fichier
#include <vector>         // Pour stocker plusieurs mangas
#include <string>         // Pour utiliser le type string
#include <algorithm>      // Pour utiliser sort()
#include <iomanip>        // Pour organiser l'affichage du tableau
#include <limits>         // Pour sécuriser la saisie utilisateur
#include <nlohmann/json.hpp> // Bibliothèque de lecture JSON

using namespace std;
using json = nlohmann::json;


// --------------------------------------------------
// 1. STRUCTURE MANGA
// --------------------------------------------------

// Cette structure représente un manga.
// Chaque manga possède un identifiant, un titre,
// un nombre de chapitres et un score.

struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};


// --------------------------------------------------
// 2. FONCTION POUR LIRE ET VALIDER UN MANGA
// --------------------------------------------------

// Cette fonction vérifie si un objet JSON contient
// les informations nécessaires pour créer un manga.
//
// Elle retourne true si le manga est valide.
// Elle retourne false si une information est incorrecte.

bool lireManga(
    const json& item,
    Manga& manga,
    string& erreur
) {
    // Vérifier que l'élément JSON est bien un objet.
    if (!item.is_object()) {
        erreur = "L'element n'est pas un objet JSON.";
        return false;
    }

    // Vérifier la présence de mal_id.
    if (!item.contains("mal_id")) {
        erreur = "Identifiant mal_id absent.";
        return false;
    }

    // Vérifier que mal_id est un entier.
    if (!item["mal_id"].is_number_integer()) {
        erreur = "Identifiant mal_id incorrect.";
        return false;
    }

    // Vérifier que l'identifiant est dans les limites d'un int.
    long long identifiant = item["mal_id"].get<long long>();

    if (identifiant <= 0 ||
        identifiant > numeric_limits<int>::max()) {
        erreur = "Identifiant hors limites.";
        return false;
    }

    manga.id = static_cast<int>(identifiant);


    // Vérifier la présence du titre.
    if (!item.contains("title")) {
        erreur = "Titre absent.";
        return false;
    }

    // Le titre doit être une chaîne de caractères.
    if (!item["title"].is_string()) {
        erreur = "Titre incorrect.";
        return false;
    }

    manga.titre = item["title"].get<string>();

    // Refuser un titre vide.
    if (manga.titre.empty()) {
        erreur = "Titre vide.";
        return false;
    }


    // Vérifier le nombre de chapitres.
    // Ce champ est facultatif.
    // -1 signifie que le nombre est inconnu.

    if (!item.contains("chapters") || item["chapters"].is_null()) {
        manga.chapitres = -1;
    }
    else {
        // Si chapters existe, il doit être un entier.
        if (!item["chapters"].is_number_integer()) {
            erreur = "Nombre de chapitres incorrect.";
            return false;
        }

        long long nombre = item["chapters"].get<long long>();

        if (nombre < 0 || nombre > numeric_limits<int>::max()) {
            erreur = "Nombre de chapitres invalide.";
            return false;
        }

        manga.chapitres = static_cast<int>(nombre);
    }


    // Vérifier la présence du score.
    if (!item.contains("score")) {
        erreur = "Score absent.";
        return false;
    }

    // Le score doit être un nombre.
    if (!item["score"].is_number()) {
        erreur = "Score incorrect.";
        return false;
    }

    manga.score = item["score"].get<double>();

    // Vérifier que le score est compris entre 0 et 10.
    if (manga.score < 0 || manga.score > 10) {
        erreur = "Score hors limites.";
        return false;
    }

    return true;
}


// --------------------------------------------------
// 3. FONCTION POUR CHARGER LE FICHIER JSON
// --------------------------------------------------

bool chargerMangas(
    const string& nomFichier,
    vector<Manga>& mangas,
    vector<string>& ignores
) {
    // Ouvrir le fichier JSON.
    ifstream fichier(nomFichier);

    // Vérifier si le fichier existe et s'ouvre.
    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir le fichier."
             << endl;
        return false;
    }

    json document;

    try {
        // Lire et transformer le contenu du fichier en JSON.
        document = json::parse(fichier);
    }
    catch (const json::parse_error& e) {
        cerr << "Erreur de syntaxe JSON : "
             << e.what() << endl;
        return false;
    }
    catch (const json::exception& e) {
        cerr << "Erreur lors de la lecture JSON : "
             << e.what() << endl;
        return false;
    }

    // Vérifier que le document principal est un objet.
    if (!document.is_object()) {
        cerr << "Erreur : le document doit etre un objet."
             << endl;
        return false;
    }

    // Vérifier que la propriété data existe.
    if (!document.contains("data")) {
        cerr << "Erreur : la propriete data est absente."
             << endl;
        return false;
    }

    // Vérifier que data est un tableau.
    if (!document["data"].is_array()) {
        cerr << "Erreur : data doit etre un tableau."
             << endl;
        return false;
    }


    // Parcourir chaque élément du tableau data.
    int numero = 0;

    for (const auto& item : document["data"]) {
        numero++;

        Manga manga;
        string erreur;

        try {
            // Vérifier et extraire les informations du manga.
            if (lireManga(item, manga, erreur)) {

                // Si le manga est valide, l'ajouter au vector.
                mangas.push_back(manga);
            }
            else {
                // Sinon, enregistrer la raison du rejet.
                ignores.push_back(
                    "Objet " + to_string(numero) +
                    " : " + erreur
                );
            }
        }
        catch (const exception& e) {
            // Une erreur sur un manga ne bloque pas les suivants.
            ignores.push_back(
                "Objet " + to_string(numero) +
                " : erreur de conversion : " + e.what()
            );
        }
    }

    return true;
}


// --------------------------------------------------
// 4. FONCTION POUR AFFICHER LES MANGAS
// --------------------------------------------------

void afficherMangas(const vector<Manga>& mangas) {

    cout << "\n";
    cout << left
         << setw(10) << "ID"
         << setw(40) << "TITRE"
         << setw(15) << "CHAPITRES"
         << setw(10) << "SCORE"
         << endl;

    cout << string(75, '-') << endl;

    // Parcourir le vector pour afficher chaque manga.
    for (const Manga& manga : mangas) {

        cout << left
             << setw(10) << manga.id
             << setw(40) << manga.titre;

        // Si le nombre de chapitres est inconnu,
        // afficher un point d'interrogation.
        if (manga.chapitres == -1) {
            cout << setw(15) << "?";
        }
        else {
            cout << setw(15) << manga.chapitres;
        }

        cout << fixed << setprecision(2)
             << manga.score << endl;
    }
}


// --------------------------------------------------
// 5. FONCTIONS DE TRI
// --------------------------------------------------

// Trier les mangas par identifiant croissant.
void trierParId(vector<Manga>& mangas) {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.id < b.id;
        });
}


// Trier les mangas par nombre de chapitres croissant.
// Les mangas dont le nombre est inconnu sont placés à la fin.
void trierParChapitres(vector<Manga>& mangas) {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {

            if (a.chapitres == -1) return false;
            if (b.chapitres == -1) return true;

            return a.chapitres < b.chapitres;
        });
}


// Trier les mangas par score décroissant.
void trierParScore(vector<Manga>& mangas) {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.score > b.score;
        });
}


// --------------------------------------------------
// 6. PROGRAMME PRINCIPAL
// --------------------------------------------------

int main() {

    vector<Manga> mangas;
    vector<string> ignores;

    // Charger les mangas depuis le fichier JSON.
    if (!chargerMangas("mangas.json", mangas, ignores)) {
        return 1;
    }

    cout << "\nChargement termine !" << endl;
    cout << "Nombre de mangas valides : "
         << mangas.size() << endl;

    // Afficher les éléments qui ont été ignorés.
    if (!ignores.empty()) {

        cout << "\n--- RAPPORT DE VALIDATION ---" << endl;

        for (const string& message : ignores) {
            cout << "- " << message << endl;
        }
    }


    // Menu principal.
    int choix;

    do {
        cout << "\n========== MANGA MANAGER ==========" << endl;
        cout << "1. Afficher les mangas par ID" << endl;
        cout << "2. Trier par nombre de chapitres" << endl;
        cout << "3. Trier par score" << endl;
        cout << "0. Quitter" << endl;
        cout << "Votre choix : ";

        // Vérifier que l'utilisateur saisit un entier.
        if (!(cin >> choix)) {
            cout << "Saisie invalide." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choix) {

            case 1:
                trierParId(mangas);
                afficherMangas(mangas);
                break;

            case 2:
                trierParChapitres(mangas);
                afficherMangas(mangas);
                break;

            case 3:
                trierParScore(mangas);
                afficherMangas(mangas);
                break;

            case 0:
                cout << "Fermeture de Manga Manager." << endl;
                break;

            default:
                cout << "Choix invalide. Reessayez." << endl;
        }

    } while (choix != 0);

    return 0;
}
