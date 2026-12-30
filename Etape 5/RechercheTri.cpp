
#include "RechercheTri.h"

#include <iostream>
#include <algorithm>
#include <cctype>

using namespace std;

// Fonction pour transformer une chaîne en minuscules
string enMinuscules(string texte) {

    for (char& caractere : texte) {
        caractere = static_cast<char>(
            tolower(static_cast<unsigned char>(caractere))
        );
    }

    return texte;
}

// =====================================
// 1. RECHERCHE PAR TITRE
// =====================================

void RechercheTri::rechercherParTitre(
    const vector<Manga>& mangas,
    string titre
) {
    string recherche = enMinuscules(titre);

    auto resultat = find_if(
        mangas.begin(),
        mangas.end(),
        [recherche](const Manga& manga) {
            return enMinuscules(manga.getTitre()).find(recherche)
                   != string::npos;
        }
    );

    if (resultat != mangas.end()) {
        cout << "\nManga trouve :\n";
        resultat->afficher();
    } else {
        cout << "\nAucun manga trouve.\n";
    }
}

// =====================================
// 2. RECHERCHE PAR ID
// =====================================

void RechercheTri::rechercherParID(
    const vector<Manga>& mangas,
    int id
) {
    auto resultat = find_if(
        mangas.begin(),
        mangas.end(),
        [id](const Manga& manga) {
            return manga.getId() == id;
        }
    );

    if (resultat != mangas.end()) {
        cout << "\nManga trouve :\n";
        resultat->afficher();
    } else {
        cout << "\nIdentifiant introuvable.\n";
    }
}

// =====================================
// 3. TRI PAR ID CROISSANT
// =====================================

void RechercheTri::trierParID(vector<Manga>& mangas) {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.getId() < b.getId();
        });

    cout << "\nTri par ID effectue.\n";
}

// =====================================
// 4. TRI PAR SCORE DECROISSANT
// =====================================

void RechercheTri::trierParScore(vector<Manga>& mangas) {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {
            return a.getScore() > b.getScore();
        });

    cout << "\nTri par score effectue.\n";
}

// =====================================
// 5. TRI PAR CHAPITRES CROISSANT
// =====================================

void RechercheTri::trierParChapitres(vector<Manga>& mangas) {

    sort(mangas.begin(), mangas.end(),
        [](const Manga& a, const Manga& b) {

            // Les chapitres inconnus (-1) vont à la fin
            if (a.getChapitres() == -1) return false;
            if (b.getChapitres() == -1) return true;

            return a.getChapitres() < b.getChapitres();
        });

    cout << "\nTri par chapitres effectue.\n";
}

// =====================================
// 6. FILTRAGE PAR SCORE MINIMAL
// =====================================

void RechercheTri::filtrerParScore(
    const vector<Manga>& mangas,
    double scoreMinimal
) {
    bool trouve = false;

    cout << "\nMangas ayant un score >= "
         << scoreMinimal << " :\n";

    for (const Manga& manga : mangas) {

        if (manga.getScore() >= scoreMinimal) {
            manga.afficher();
            trouve = true;
        }
    }

    if (!trouve) {
        cout << "Aucun manga ne correspond au filtre.\n";
    }
}

// =====================================
// 7. TOP 5 DES MEILLEURS MANGAS
// =====================================

void RechercheTri::afficherTop5(
    const vector<Manga>& mangas
) {
    // Copie pour ne pas modifier la collection originale
    vector<Manga> classement = mangas;

    // Trier par score décroissant
    sort(classement.begin(), classement.end(),
        [](const Manga& a, const Manga& b) {
            return a.getScore() > b.getScore();
        });

    cout << "\n========== TOP 5 ==========\n";

    int limite = min(5, static_cast<int>(classement.size()));

    for (int i = 0; i < limite; i++) {
        cout << "\nPosition " << i + 1 << endl;
        classement[i].afficher();
    }

    if (limite == 0) {
        cout << "Aucun manga disponible.\n";
    }
}
