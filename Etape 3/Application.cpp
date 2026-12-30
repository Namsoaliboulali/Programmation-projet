
#include "Application.h"

#include <iostream>
#include <limits>
#include <string>
#include <optional>
#include <stdexcept>

using namespace std;


// ------------------------------------------
// AFFICHER LE MENU
// ------------------------------------------

void Application::afficherMenu() const {

    cout << "\n========== MANGA MANAGER ==========" << endl;
    cout << "1. Afficher tous les mangas" << endl;
    cout << "2. Ajouter un manga" << endl;
    cout << "3. Rechercher un manga" << endl;
    cout << "4. Supprimer un manga" << endl;
    cout << "5. Trier par ID" << endl;
    cout << "6. Trier par score" << endl;
    cout << "0. Quitter" << endl;
    cout << "Votre choix : ";
}


// ------------------------------------------
// AJOUTER UN MANGA
// ------------------------------------------

void Application::ajouterManga() {

    int id;
    int nombreChapitres;
    double score;
    string titre;

    cout << "\n--- AJOUTER UN MANGA ---" << endl;

    cout << "ID : ";

    if (!(cin >> id)) {
        cout << "Saisie incorrecte." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Titre : ";
    getline(cin, titre);

    cout << "Nombre de chapitres (-1 si inconnu) : ";

    if (!(cin >> nombreChapitres)) {
        cout << "Saisie incorrecte." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Score (entre 0 et 10) : ";

    if (!(cin >> score)) {
        cout << "Saisie incorrecte." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    try {
        // -1 signifie que le nombre de chapitres est inconnu.
        optional<int> chapitres = nullopt;

        if (nombreChapitres >= 0) {
            chapitres = nombreChapitres;
        }
        else if (nombreChapitres != -1) {
            cout << "Nombre de chapitres invalide." << endl;
            return;
        }

        // Construire un nouvel objet Manga.
        Manga manga(id, titre, chapitres, score);

        // Demander à la bibliothèque de l'ajouter.
        bibliotheque.ajouterManga(manga);
    }
    catch (const exception& e) {
        cout << "Erreur : " << e.what() << endl;
    }
}


// ------------------------------------------
// RECHERCHER UN MANGA
// ------------------------------------------

void Application::rechercherManga() {

    string titre;

    cout << "\nTitre du manga a rechercher : ";
    getline(cin, titre);

    // La bibliothèque effectue la recherche.
    const Manga* resultat =
        bibliotheque.rechercherParTitre(titre);

    if (resultat != nullptr) {
        cout << "\nManga trouve !" << endl;
        resultat->afficherInformations();
    }
    else {
        cout << "Aucun manga trouve." << endl;
    }
}


// ------------------------------------------
// SUPPRIMER UN MANGA
// ------------------------------------------

void Application::supprimerManga() {

    int id;

    cout << "\nID du manga a supprimer : ";

    if (!(cin >> id)) {
        cout << "Saisie incorrecte." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bibliotheque.supprimerManga(id);
}


// ------------------------------------------
// LANCER L'APPLICATION
// ------------------------------------------

void Application::lancer() {

    // Charger les données au démarrage.
    bibliotheque.chargerDepuisFichier("mangas.json");

    int choix;

    do {
        afficherMenu();

        if (!(cin >> choix)) {
            cout << "Veuillez saisir un nombre." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        // Nettoyer le retour à la ligne après la saisie.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choix) {

            case 1:
                bibliotheque.afficherTous();
                break;

            case 2:
                ajouterManga();
                break;

            case 3:
                rechercherManga();
                break;

            case 4:
                supprimerManga();
                break;

            case 5:
                bibliotheque.trierParId();
                cout << "Tri par ID effectue." << endl;
                bibliotheque.afficherTous();
                break;

            case 6:
                bibliotheque.trierParScore();
                cout << "Tri par score effectue." << endl;
                bibliotheque.afficherTous();
                break;

            case 0:
                cout << "Fermeture de Manga Manager." << endl;
                break;

            default:
                cout << "Choix invalide." << endl;
        }

    } while (choix != 0);
}
