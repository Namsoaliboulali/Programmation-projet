
// Inclure les bibliothèques Windows en premier
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

// Inclure ensuite les fichiers du projet
#include "Application.h"

#include <iostream>
#include <filesystem>
#include <cstdint>

using namespace std;
namespace fs = std::filesystem;


// =====================================================
// FONCTION 1 : OUVRIR UN FICHIER MULTIMEDIA
// =====================================================

void ouvrirMedia(const string& chemin, const string& typeMedia) {

    // Vérifier si le chemin est vide
    if (chemin.empty()) {
        cout << "Aucun fichier " << typeMedia << " n'est indique." << endl;
        return;
    }

    // Vérifier si le fichier existe réellement
    error_code erreur;

    if (!fs::exists(fs::path(chemin), erreur) || erreur) {
        cout << "Fichier introuvable : " << chemin << endl;
        return;
    }

    // Demander à Windows d'ouvrir le fichier
    // avec l'application adaptée (lecteur vidéo ou visionneuse)
    auto resultat = ShellExecuteW(
        nullptr,
        L"open",
        fs::path(chemin).c_str(),
        nullptr,
        nullptr,
        SW_SHOWNORMAL
    );

    // Vérifier si Windows a réussi à lancer l'application
    if (reinterpret_cast<intptr_t>(resultat) <= 32) {
        cout << "Impossible d'ouvrir le fichier." << endl;
    } else {
        cout << "Ouverture du fichier..." << endl;
    }
}


// =====================================================
// FONCTION 2 : AFFICHER LE MENU DES MEDIAS
// =====================================================

void consulterMedias(const BibliothequeMangas& bibliotheque, int id) {

    // Chercher le manga correspondant à l'identifiant
    const Manga* mangaTrouve = nullptr;

    for (const Manga& manga : bibliotheque.getMangas()) {
        if (manga.getId() == id) {
            mangaTrouve = &manga;
            break;
        }
    }

    // Vérifier que le manga existe
    if (mangaTrouve == nullptr) {
        cout << "Manga introuvable." << endl;
        return;
    }

    // Récupérer les chemins des fichiers multimédias
    Media media = mangaTrouve->getMedia();

    int choixMedia;

    // Afficher le sous-menu jusqu'à ce que l'utilisateur retourne
    do {
        cout << "\n========== MEDIAS DU MANGA ==========" << endl;
        cout << "1. Afficher la couverture" << endl;
        cout << "2. Lire la bande-annonce" << endl;
        cout << "0. Retour au menu principal" << endl;
        cout << "=====================================" << endl;
        cout << "Votre choix : ";

        // Vérifier que l'utilisateur saisit un nombre
        if (!(cin >> choixMedia)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Veuillez saisir un nombre valide." << endl;
            continue;
        }

        switch (choixMedia) {

            case 1:
                // Ouvrir l'image de couverture
                ouvrirMedia(media.cover, "image");
                break;

            case 2:
                // Ouvrir la bande-annonce vidéo
                ouvrirMedia(media.trailer, "video");
                break;

            case 0:
                // Retourner au menu principal
                cout << "Retour au menu principal." << endl;
                break;

            default:
                cout << "Choix invalide." << endl;
        }

    } while (choixMedia != 0);
}


// =====================================================
// FONCTION 3 : AFFICHER LE MENU PRINCIPAL
// =====================================================

void Application::afficherMenu() const {

    cout << "\n========== MANGA MANAGER ==========" << endl;
    cout << "1. Afficher tous les mangas" << endl;
    cout << "2. Rechercher un manga" << endl;
    cout << "3. Afficher les details d'un manga" << endl;
    cout << "4. Supprimer un manga" << endl;
    cout << "5. Trier par ID" << endl;
    cout << "6. Trier par score" << endl;
    cout << "0. Quitter" << endl;
    cout << "===================================" << endl;
    cout << "Votre choix : ";
}


// =====================================================
// FONCTION 4 : LANCER L'APPLICATION
// =====================================================

void Application::lancer() {

    // Charger les mangas depuis le fichier JSON
    if (!bibliotheque.chargerDepuisFichier("mangas.json")) {
        cout << "Attention : chargement impossible." << endl;
    }

    int choix;

    // Boucle principale du programme
    do {

        afficherMenu();

        // Vérifier la saisie du menu
        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Veuillez saisir un nombre valide." << endl;
            continue;
        }

        switch (choix) {

            case 1:
                // Afficher tous les mangas
                bibliotheque.afficherTous();
                break;

            case 2: {
                // Rechercher un manga par son ID
                int id;

                cout << "Entrez l'ID du manga : ";

                if (cin >> id) {
                    bibliotheque.rechercher(id);
                } else {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "ID invalide." << endl;
                }

                break;
            }

            case 3: {
                // Afficher les détails puis proposer les médias
                int id;

                cout << "Entrez l'ID du manga : ";

                if (cin >> id) {

                    // Étape 1 : afficher les informations du manga
                    bibliotheque.rechercher(id);

                    // Étape 2 : ouvrir le sous-menu multimédia
                    consulterMedias(bibliotheque, id);

                } else {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "ID invalide." << endl;
                }

                break;
            }

            case 4: {
                // Supprimer un manga
                int id;

                cout << "ID du manga a supprimer : ";

                if (cin >> id) {
                    bibliotheque.supprimer(id);
                } else {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "ID invalide." << endl;
                }

                break;
            }

            case 5:
                // Trier les mangas par identifiant
                bibliotheque.trierParId();
                cout << "Tri par ID effectue." << endl;
                bibliotheque.afficherTous();
                break;

            case 6:
                // Trier les mangas par score décroissant
                bibliotheque.trierParScore();
                cout << "Tri par score effectue." << endl;
                bibliotheque.afficherTous();
                break;

            case 0:
                // Fermer l'application
                cout << "Fermeture de Manga Manager." << endl;
                break;

            default:
                cout << "Choix invalide." << endl;
        }

    } while (choix != 0);
}
