
#include "Application.h"

#include <iostream>
#include <limits>
#include <string>
#include <optional>
#include <stdexcept>

using namespace std;


// ==========================================
// 1. AFFICHER LE MENU PRINCIPAL
// ==========================================

void Application::afficherMenu() const {

    cout << "\n========================================" << endl;
    cout << "              MANGA MANAGER" << endl;
    cout << "========================================" << endl;

    cout << "1. Afficher tous les mangas" << endl;
    cout << "2. Rechercher un manga" << endl;
    cout << "3. Top 5" << endl;
    cout << "4. Trier les mangas" << endl;
    cout << "5. Consulter les details" << endl;
    cout << "6. Ajouter / modifier / supprimer" << endl;
    cout << "9. Parametres" << endl;
    cout << "0. Quitter" << endl;

    cout << "\nVotre choix : ";
}


// ==========================================
// 2. TRAITER LE CHOIX
// ==========================================

void Application::traiterChoix(int choix) {

    switch (choix) {

        case 1:
            bibliotheque.afficherTous();
            break;

        case 2:
            menuRecherche();
            break;

        case 3:
            afficherTop5();
            break;

        case 4:
            menuTri();
            break;

        case 5:
            afficherDetails();
            break;

        case 6:
            menuGestion();
            break;

        case 9:
            menuParametres();
            break;

        case 0:
            cout << "Fermeture de Manga Manager..." << endl;
            break;

        default:
            cout << "Choix invalide." << endl;
    }
}


// ==========================================
// 3. MENU RECHERCHE
// ==========================================

void Application::menuRecherche() {

    int choix;

    cout << "\n========== RECHERCHE ==========" << endl;
    cout << "1. Rechercher par titre" << endl;
    cout << "2. Rechercher par ID" << endl;
    cout << "0. Retour" << endl;

    cout << "Votre choix : ";

    if (!(cin >> choix)) {
        cout << "Saisie invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choix) {

        case 1: {

            string titre;

            cout << "Titre du manga : ";
            getline(cin, titre);

            const Manga* resultat =
                bibliotheque.rechercherParTitre(titre);

            if (resultat != nullptr) {
                cout << "\nManga trouve !" << endl;
                resultat->afficherInformations();
            } else {
                cout << "Aucun manga trouve." << endl;
            }

            break;
        }

        case 2:
            cout << "Recherche par ID a completer." << endl;
            break;

        case 0:
            cout << "Retour au menu principal." << endl;
            break;

        default:
            cout << "Choix invalide." << endl;
    }
}


// ==========================================
// 4. MENU TRI
// ==========================================

void Application::menuTri() {

    int choix;

    cout << "\n========== TRI DES MANGAS ==========" << endl;
    cout << "1. Trier par ID" << endl;
    cout << "2. Trier par score" << endl;
    cout << "0. Retour" << endl;

    cout << "Votre choix : ";

    if (!(cin >> choix)) {
        cout << "Saisie invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choix) {

        case 1:
            bibliotheque.trierParId();
            cout << "Tri par ID effectue." << endl;
            bibliotheque.afficherTous();
            break;

        case 2:
            bibliotheque.trierParScore();
            cout << "Tri par score effectue." << endl;
            bibliotheque.afficherTous();
            break;

        case 0:
            cout << "Retour au menu principal." << endl;
            break;

        default:
            cout << "Choix invalide." << endl;
    }
}


// ==========================================
// 5. MENU GESTION
// ==========================================

void Application::menuGestion() {

    int choix;

    cout << "\n========== GESTION DES MANGAS ==========" << endl;
    cout << "1. Ajouter un manga" << endl;
    cout << "2. Modifier un manga" << endl;
    cout << "3. Supprimer un manga" << endl;
    cout << "0. Retour" << endl;

    cout << "Votre choix : ";

    if (!(cin >> choix)) {
        cout << "Saisie invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choix) {

        case 1:
            ajouterManga();
            break;

        case 2:
            modifierManga();
            break;

        case 3:
            supprimerManga();
            break;

        case 0:
            cout << "Retour au menu principal." << endl;
            break;

        default:
            cout << "Choix invalide." << endl;
    }
}


// ==========================================
// 6. AJOUTER UN MANGA
// ==========================================

void Application::ajouterManga() {

    int id;
    int chapitres;
    double score;
    string titre;

    cout << "\n========== AJOUTER UN MANGA ==========" << endl;

    cout << "ID : ";

    if (!(cin >> id)) {
        cout << "ID invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Titre : ";
    getline(cin, titre);

    cout << "Nombre de chapitres (-1 si inconnu) : ";

    if (!(cin >> chapitres)) {
        cout << "Nombre invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Score entre 0 et 10 : ";

    if (!(cin >> score)) {
        cout << "Score invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    try {

        optional<int> nombreChapitres = nullopt;

        if (chapitres >= 0) {
            nombreChapitres = chapitres;
        } else if (chapitres != -1) {
            cout << "Nombre de chapitres invalide." << endl;
            return;
        }

        Manga manga(id, titre, nombreChapitres, score);

        bibliotheque.ajouterManga(manga);

    }
    catch (const exception& e) {
        cout << "Erreur : " << e.what() << endl;
    }
}


// ==========================================
// 7. MODIFIER UN MANGA
// ==========================================

void Application::modifierManga() {

    cout << "\nLa modification sera completee a l'etape 5." << endl;
}


// ==========================================
// 8. SUPPRIMER UN MANGA
// ==========================================

void Application::supprimerManga() {

    int id;

    cout << "\nID du manga a supprimer : ";

    if (!(cin >> id)) {
        cout << "ID invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bibliotheque.supprimerManga(id);
}


// ==========================================
// 9. TOP 5
// ==========================================

void Application::afficherTop5() {

    cout << "\n========== TOP 5 ==========" << endl;
    cout << "Fonctionnalite a completer a l'etape 5." << endl;
}


// ==========================================
// 10. DETAILS
// ==========================================

void Application::afficherDetails() {

    cout << "\n========== DETAILS D'UN MANGA ==========" << endl;
    cout << "Fonctionnalite a completer a l'etape 5." << endl;
}


// ==========================================
// 11. PARAMETRES
// ==========================================

void Application::menuParametres() {

    int choix;

    cout << "\n========== PARAMETRES ==========" << endl;
    cout << "1. Informations sur l'application" << endl;
    cout << "2. Nombre de mangas" << endl;
    cout << "0. Retour" << endl;

    cout << "Votre choix : ";

    if (!(cin >> choix)) {
        cout << "Saisie invalide." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choix) {

        case 1:
            cout << "MANGA MANAGER est une application de gestion de mangas." << endl;
            break;

        case 2:
            cout << "Nombre de mangas : "
                 << bibliotheque.getNombreMangas() << endl;
            break;

        case 0:
            cout << "Retour au menu principal." << endl;
            break;

        default:
            cout << "Choix invalide." << endl;
    }
}


// ==========================================
// 12. LANCER L'APPLICATION
// ==========================================

void Application::lancer() {

    // Charger les mangas depuis le fichier JSON.
    bibliotheque.chargerDepuisFichier("mangas.json");

    int choix = -1;

    do {

        afficherMenu();

        if (!(cin >> choix)) {

            cout << "Veuillez saisir un nombre." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            choix = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        traiterChoix(choix);

    } while (choix != 0);
}
