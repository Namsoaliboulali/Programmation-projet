
#include <iostream>   // Affichage et saisie dans la console
#include <iomanip>   // Mise en forme du tableau (setw, setprecision)
#include <string>    // Manipulation des chaînes de caractères
#include <vector>    // Stockage dynamique des mangas
#include <fstream>   // Lecture du fichier mangas.json
#include <sstream>   // Lecture du contenu du fichier sous forme de chaîne
#include <cctype>    // Utilisation de isspace() pour détecter les espaces

using namespace std;


// =====================================================
// 1. STRUCTURE MANGA
// =====================================================

// La structure Manga regroupe les informations d'un manga.
// Chaque manga possède un identifiant, un titre,
// un nombre de chapitres et un score.

struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};


// =====================================================
// 2. FONCTION VALEUR()
// =====================================================

// Cette fonction recherche une clé dans un objet JSON
// et retourne la valeur correspondante sous forme de chaîne.
// Elle gère les espaces, les chaînes de caractères,
// les nombres et la valeur null.

string valeur(const string& obj, const string& cle) {

    // Construction du nom de la clé recherchée.
    string motif = "\"" + cle + "\"";

    // Recherche de la clé dans l'objet JSON.
    size_t p = obj.find(motif);

    // Si la clé n'existe pas, on retourne une chaîne vide.
    if (p == string::npos)
        return "";

    // On avance après le nom de la clé.
    p += motif.size();

    // On ignore les espaces avant les deux-points.
    while (p < obj.size() &&
           isspace(static_cast<unsigned char>(obj[p]))) {
        p++;
    }

    // Vérification de la présence des deux-points.
    if (p >= obj.size() || obj[p] != ':')
        return "";

    p++;

    // On ignore les espaces après les deux-points.
    while (p < obj.size() &&
           isspace(static_cast<unsigned char>(obj[p]))) {
        p++;
    }

    if (p >= obj.size())
        return "";

    // CAS 1 : la valeur est une chaîne de caractères.
    if (obj[p] == '"') {

        size_t debut = p + 1;
        size_t fin = debut;

        // Recherche du guillemet fermant.
        while (fin < obj.size()) {

            // On vérifie que le guillemet n'est pas échappé.
            if (obj[fin] == '"' && obj[fin - 1] != '\\')
                break;

            fin++;
        }

        // Si aucun guillemet fermant n'est trouvé.
        if (fin >= obj.size())
            return "";

        // Retourne le contenu de la chaîne.
        return obj.substr(debut, fin - debut);
    }

    // CAS 2 : la valeur est un nombre ou null.
    // On cherche la virgule ou la fin de l'objet.
    size_t fin = obj.find_first_of(",}", p);

    if (fin == string::npos)
        return "";

    string resultat = obj.substr(p, fin - p);

    // Suppression des espaces au début et à la fin.
    size_t debut = resultat.find_first_not_of(" \t\n\r");

    if (debut == string::npos)
        return "";

    size_t dernier = resultat.find_last_not_of(" \t\n\r");

    return resultat.substr(debut, dernier - debut + 1);
}


// =====================================================
// 3. FONCTION PRINCIPALE : MAIN()
// =====================================================

int main() {

    // Création d'un vector pour stocker tous les mangas.
    vector<Manga> liste;


    // -------------------------------------------------
    // 3.1 OUVERTURE DU FICHIER JSON
    // -------------------------------------------------

    // Ouverture du fichier mangas.json en lecture.
    ifstream fichier("mangas.json");

    // Vérification de l'ouverture du fichier.
    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir mangas.json"
             << endl;
        return 1;
    }


    // -------------------------------------------------
    // 3.2 LECTURE DU CONTENU DU FICHIER
    // -------------------------------------------------

    // Création d'un stringstream pour récupérer
    // l'intégralité du contenu du fichier.
    stringstream buffer;

    // Copie du contenu du fichier dans le buffer.
    buffer << fichier.rdbuf();

    // Conversion du contenu en chaîne de caractères.
    string REPONSE = buffer.str();

    // Fermeture du fichier après la lecture.
    fichier.close();


    // -------------------------------------------------
    // 3.3 RECHERCHE DU TABLEAU DATA
    // -------------------------------------------------

    // Recherche de la clé "data" dans le fichier JSON.
    size_t pos = REPONSE.find("\"data\"");

    // Si le tableau data n'existe pas.
    if (pos == string::npos) {
        cerr << "Erreur : tableau data introuvable."
             << endl;
        return 1;
    }

    // Recherche du crochet ouvrant du tableau.
    pos = REPONSE.find('[', pos);

    // Vérification de la présence du tableau.
    if (pos == string::npos) {
        cerr << "Erreur : tableau JSON invalide."
             << endl;
        return 1;
    }


    // -------------------------------------------------
    // 3.4 EXTRACTION DES OBJETS MANGA
    // -------------------------------------------------

    // Parcours du contenu pour rechercher chaque objet
    // représenté par des accolades { }.
    while ((pos = REPONSE.find('{', pos)) != string::npos) {

        // Recherche de la fin de l'objet.
        size_t fin = REPONSE.find('}', pos);

        // Vérification de la validité de l'objet.
        if (fin == string::npos) {
            cerr << "Erreur : objet JSON invalide."
                 << endl;
            return 1;
        }

        // Extraction de l'objet JSON dans une chaîne.
        string obj = REPONSE.substr(pos, fin - pos + 1);

        try {

            // Création d'un nouvel objet Manga.
            Manga m;

            // Extraction des différentes informations.
            string id = valeur(obj, "mal_id");
            string titre = valeur(obj, "title");
            string ch = valeur(obj, "chapters");
            string score = valeur(obj, "score");


            // -------------------------------------------------
            // 3.5 VERIFICATION DES DONNEES OBLIGATOIRES
            // -------------------------------------------------

            // L'identifiant, le titre et le score
            // doivent obligatoirement être renseignés.
            if (id.empty() || titre.empty() ||
                score.empty()) {

                cerr << "Manga ignore : donnee obligatoire absente."
                     << endl;

                pos = fin + 1;
                continue;
            }


            // -------------------------------------------------
            // 3.6 CONVERSION DE L'IDENTIFIANT
            // -------------------------------------------------

            // stoi() transforme une chaîne en entier.
            size_t caracteresID = 0;
            m.id = stoi(id, &caracteresID);

            // Vérification de la conversion et de la validité.
            if (caracteresID != id.size() || m.id <= 0)
                throw invalid_argument("Identifiant invalide");


            // -------------------------------------------------
            // 3.7 RECUPERATION DU TITRE
            // -------------------------------------------------

            // Affectation du titre à l'objet Manga.
            m.titre = titre;


            // -------------------------------------------------
            // 3.8 GESTION DU NOMBRE DE CHAPITRES
            // -------------------------------------------------

            // Si chapters vaut null ou est absent,
            // on utilise -1 pour représenter une valeur inconnue.
            if (ch == "null" || ch.empty()) {
                m.chapitres = -1;
            }
            else {

                // Conversion du nombre de chapitres en entier.
                size_t caracteresChapitres = 0;

                m.chapitres = stoi(ch, &caracteresChapitres);

                // Vérification de la valeur obtenue.
                if (caracteresChapitres != ch.size() ||
                    m.chapitres < 0) {
                    throw invalid_argument("Nombre de chapitres invalide");
                }
            }


            // -------------------------------------------------
            // 3.9 CONVERSION DU SCORE
            // -------------------------------------------------

            // stod() transforme une chaîne en nombre décimal.
            size_t caracteresScore = 0;

            m.score = stod(score, &caracteresScore);

            // Vérification du score.
            // Un score doit être compris entre 0 et 10.
            if (caracteresScore != score.size() ||
                m.score < 0 || m.score > 10) {
                throw invalid_argument("Score invalide");
            }


            // -------------------------------------------------
            // 3.10 STOCKAGE DANS LE VECTOR
            // -------------------------------------------------

            // Ajout du manga dans le vector.
            liste.push_back(m);

        }

        // Gestion des erreurs de conversion ou de données.
        catch (const exception& e) {

            cerr << "Erreur de lecture d'un manga : "
                 << e.what() << endl;
        }

        // Passage à l'objet suivant dans le fichier.
        pos = fin + 1;
    }


    // =====================================================
    // 4. AFFICHAGE DES MANGAS
    // =====================================================

    // Affichage des titres des colonnes.
    cout << left
         << setw(8) << "ID"
         << setw(38) << "Titre"
         << setw(10) << "Chap."
         << "Score\n";

    // Ligne de séparation du tableau.
    cout << string(66, '-') << "\n";


    // Parcours du vector pour afficher chaque manga.
    for (const auto& m : liste) {

        // Limitation de la longueur du titre affiché.
        string titreAffiche = (m.titre.size() > 35)
            ? m.titre.substr(0, 32) + "..."
            : m.titre;

        // Affichage des informations du manga.
        cout << left
             << setw(8) << m.id
             << setw(38) << titreAffiche

             // Affichage de ? si le nombre de chapitres est inconnu.
             << setw(10) << (m.chapitres < 0
                 ? string("?")
                 : to_string(m.chapitres))

             // Affichage du score avec deux chiffres après la virgule.
             << fixed << setprecision(2)
             << m.score << "\n";
    }


    // -------------------------------------------------
    // 5. BILAN DU CHARGEMENT
    // -------------------------------------------------

    // Affichage du nombre total de mangas chargés.
    cout << "\nTotal charge : "
         << liste.size()
         << " mangas.\n";


    // Fin normale du programme.
    return 0;
}
