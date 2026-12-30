#include "Application.h"
#include <iostream>

using namespace std;

// Afficher le menu principal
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

// Lancer l'application
void Application::lancer() {

    // Charger les mangas depuis le fichier JSON
    if (!bibliotheque.chargerDepuisFichier("mangas.json")) {
        cout << "Attention : chargement impossible." << endl;
    }

    int choix;

    // Boucle principale du programme
    do {

        afficherMenu();

        // Vérifier que l'utilisateur saisit un nombre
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
                // Afficher les détails d'un manga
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
                // Trier par ID
                bibliotheque.trierParId();

                cout << "Tri par ID effectue." << endl;
                bibliotheque.afficherTous();
                break;

            case 6:
                // Trier par score
                bibliotheque.trierParScore();

                cout << "Tri par score effectue." << endl;
                bibliotheque.afficherTous();
                break;

            case 0:
                // Quitter l'application
                cout << "Fermeture de Manga Manager." << endl;
                break;

            default:
                cout << "Choix invalide." << endl;
        }

    } while (choix != 0);
}