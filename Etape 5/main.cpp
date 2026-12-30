
#include <iostream>
#include <vector>
#include <limits>

#include "Manga.h"
#include "RechercheTri.h"

using namespace std;

// Afficher toute la collection
void afficherTous(const vector<Manga>& mangas) {

    cout << "\n========== LISTE DES MANGAS ==========\n";

    if (mangas.empty()) {
        cout << "La collection est vide.\n";
        return;
    }

    for (const Manga& manga : mangas) {
        manga.afficher();
    }
}

int main() {

    // Collection de mangas pour les tests
    vector<Manga> mangas = {
        Manga(5, "Naruto", 700, 8.5),
        Manga(2, "One Piece", 1100, 9.2),
        Manga(8, "Bleach", 686, 8.1),
        Manga(1, "Attack on Titan", 139, 9.0),
        Manga(4, "Death Note", 108, 9.1),
        Manga(7, "Demon Slayer", 205, 8.7),
        Manga(9, "Berserk", -1, 9.4)
    };

    int choix;

    do {

        cout << "\n========== MANGA MANAGER - ETAPE 5 ==========\n";
        cout << "1. Afficher tous les mangas\n";
        cout << "2. Rechercher par titre\n";
        cout << "3. Rechercher par ID\n";
        cout << "4. Trier par ID\n";
        cout << "5. Trier par score\n";
        cout << "6. Trier par chapitres\n";
        cout << "7. Filtrer par score minimal\n";
        cout << "8. Afficher le Top 5\n";
        cout << "0. Quitter\n";

        cout << "\nVotre choix : ";

        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Veuillez entrer un nombre valide.\n";
            continue;
        }

        switch (choix) {

            case 1:
                afficherTous(mangas);
                break;

            case 2: {
                string titre;

                cout << "Entrez le titre a rechercher : ";
                getline(cin >> ws, titre);

                RechercheTri::rechercherParTitre(mangas, titre);
                break;
            }

            case 3: {
                int id;

                cout << "Entrez l'ID : ";
                cin >> id;

                RechercheTri::rechercherParID(mangas, id);
                break;
            }

            case 4:
                RechercheTri::trierParID(mangas);
                afficherTous(mangas);
                break;

            case 5:
                RechercheTri::trierParScore(mangas);
                afficherTous(mangas);
                break;

            case 6:
                RechercheTri::trierParChapitres(mangas);
                afficherTous(mangas);
                break;

            case 7: {
                double score;

                cout << "Entrez le score minimal : ";
                cin >> score;

                RechercheTri::filtrerParScore(mangas, score);
                break;
            }

            case 8:
                RechercheTri::afficherTop5(mangas);
                break;

            case 0:
                cout << "Fin du programme.\n";
                break;

            default:
                cout << "Choix invalide.\n";
        }

    } while (choix != 0);

    return 0;
}
