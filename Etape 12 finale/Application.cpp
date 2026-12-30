// Inclure les bibliotheques Windows en premier
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#endif

#include "Application.h"

#include <iostream>
#include <filesystem>
#include <cstdint>
#include <limits>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;

namespace {

void nettoyerCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void ouvrirMedia(const string& chemin, const string& typeMedia) {
    if (chemin.empty()) {
        cout << "Aucun fichier " << typeMedia << " n'est indique." << endl;
        return;
    }

    error_code erreur;
    if (!fs::exists(fs::path(chemin), erreur) || erreur) {
        cout << "Fichier introuvable : " << chemin << endl;
        return;
    }

#ifdef _WIN32
    auto resultat = ShellExecuteW(
        nullptr,
        L"open",
        fs::path(chemin).c_str(),
        nullptr,
        nullptr,
        SW_SHOWNORMAL
    );
    if (reinterpret_cast<intptr_t>(resultat) <= 32) {
        cout << "Impossible d'ouvrir le fichier." << endl;
    } else {
        cout << "Ouverture du fichier..." << endl;
    }
#else
    cout << "Ouverture externe non configuree sur cet OS : " << chemin << endl;
#endif
}

} // namespace

void Application::effacerEcran() const {
    cout << "\033[2J\033[H";
}

void Application::afficherMenu() const {
    if (modeCompact) {
        cout << "\n[1] Liste [2] Recherche [3] Top 5 [4] Tri [5] Details/Medias [6] CRUD [7] Parametres [8] Sauvegarder [0] Quitter\nChoix : ";
        return;
    }
    cout << "\n========== MANGA MANAGER ==========" << endl;
    cout << "1. Afficher tous les mangas" << endl;
    cout << "2. Rechercher / Filtrer" << endl;
    cout << "3. Top 5 mangas" << endl;
    cout << "4. Trier les mangas" << endl;
    cout << "5. Details, medias & audio d'un manga" << endl;
    cout << "6. Gestion CRUD (ajouter / modifier / supprimer)" << endl;
    cout << "7. Parametres & affichage" << endl;
    cout << "8. Sauvegarder maintenant" << endl;
    cout << "0. Quitter (avec sauvegarde)" << endl;
    cout << "===================================" << endl;
    cout << "Votre choix : ";
}

void Application::menuRecherche() const {
    int choix;
    cout << "\n--- RECHERCHE & FILTRES ---" << endl;
    cout << "1. Par ID" << endl;
    cout << "2. Par titre (insensible a la casse)" << endl;
    cout << "3. Par personnage (global)" << endl;
    cout << "4. Filtrer par score minimal et genre" << endl;
    cout << "0. Retour" << endl;
    cout << "Choix : ";
    if (!(cin >> choix)) { nettoyerCin(); return; }
    nettoyerCin();

    if (choix == 1) {
        int id;
        cout << "ID : ";
        if (cin >> id) bibliotheque.rechercher(id);
        else { nettoyerCin(); cout << "ID invalide." << endl; }
    } else if (choix == 2) {
        string motif;
        cout << "Titre (ou partie) : ";
        getline(cin, motif);
        bibliotheque.rechercherParTitre(motif);
    } else if (choix == 3) {
        string motif;
        cout << "Nom du personnage : ";
        getline(cin, motif);
        bibliotheque.rechercherPersonnageGlobal(motif);
    } else if (choix == 4) {
        double scoreMin = 0.0;
        string genre;
        cout << "Score minimal (ex: 8.5) : ";
        if (!(cin >> scoreMin)) { nettoyerCin(); cout << "Score invalide." << endl; return; }
        nettoyerCin();
        cout << "Genre (laisser vide pour tous) : ";
        getline(cin, genre);
        bibliotheque.filtrer(scoreMin, genre);
    }
}

void Application::menuTri() {
    int choix;
    cout << "\n--- TRI ---" << endl;
    cout << "1. Par ID croissant" << endl;
    cout << "2. Par score decroissant" << endl;
    cout << "3. Par chapitres decroissant (inconnus a la fin)" << endl;
    cout << "Choix : ";
    if (!(cin >> choix)) { nettoyerCin(); return; }
    if (choix == 1) bibliotheque.trierParId();
    else if (choix == 2) bibliotheque.trierParScore();
    else if (choix == 3) bibliotheque.trierParChapitres();
    else { cout << "Choix invalide." << endl; return; }
    bibliotheque.afficherTous();
}

void Application::menuAudio(int mangaId) {
    Manga* m = bibliotheque.trouverParIdMutable(mangaId);
    if (!m) { cout << "Manga introuvable." << endl; return; }
    Media& media = m->getMediaMutable();
    string etat = "Arrete";
    int choix;
    do {
        cout << "\n--- AUDIO : " << m->getTitre() << " ---" << endl;
        cout << "Fichier : " << (media.audio.empty() ? "(aucun)" : media.audio) << endl;
        cout << "Active : " << (media.audioEnabled ? "OUI" : "NON")
             << " | Volume piste : " << media.audioVolume << "%"
             << " | Global : " << volumeGlobal << "%"
             << " | Etat : " << etat << endl;
        cout << "1. Activer / Desactiver" << endl;
        cout << "2. Lire (lecteur externe)" << endl;
        cout << "3. Pause" << endl;
        cout << "4. Reprendre" << endl;
        cout << "5. Arreter" << endl;
        cout << "6. Changer le volume de la piste (0-100)" << endl;
        cout << "0. Retour" << endl;
        cout << "Choix : ";
        if (!(cin >> choix)) { nettoyerCin(); continue; }
        switch (choix) {
            case 1: media.audioEnabled = !media.audioEnabled; break;
            case 2:
                if (!media.audioEnabled) cout << "Audio desactive pour ce manga." << endl;
                else { ouvrirMedia(media.audio, "audio"); etat = "Lecture"; }
                break;
            case 3: etat = "En pause"; break;
            case 4: if (etat == "En pause") etat = "Lecture"; break;
            case 5: etat = "Arrete"; break;
            case 6: {
                int v;
                cout << "Nouveau volume (0-100) : ";
                if (cin >> v) media.audioVolume = clamp(v, 0, 100);
                else { nettoyerCin(); cout << "Valeur invalide." << endl; }
                break;
            }
            case 0: break;
            default: cout << "Choix invalide." << endl;
        }
    } while (choix != 0);
}

void Application::menuDetailsEtMedias() {
    int id;
    cout << "Entrez l'ID du manga : ";
    if (!(cin >> id)) { nettoyerCin(); cout << "ID invalide." << endl; return; }
    const Manga* m = bibliotheque.trouverParId(id);
    if (!m) { cout << "Manga introuvable." << endl; return; }
    bibliotheque.afficherDetails(*m);

    int choix;
    do {
        cout << "\n--- MEDIAS DU MANGA ---" << endl;
        cout << "1. Afficher la couverture" << endl;
        cout << "2. Lire la bande-annonce" << endl;
        cout << "3. Gerer l'audio" << endl;
        cout << "0. Retour" << endl;
        cout << "Choix : ";
        if (!(cin >> choix)) { nettoyerCin(); continue; }
        if (choix == 1) ouvrirMedia(m->getMedia().cover, "image");
        else if (choix == 2) ouvrirMedia(m->getMedia().trailer, "video");
        else if (choix == 3) menuAudio(id);
    } while (choix != 0);
}

void Application::menuCrud() {
    int choix;
    cout << "\n--- GESTION CRUD ---" << endl;
    cout << "1. Ajouter un manga" << endl;
    cout << "2. Modifier un manga" << endl;
    cout << "3. Supprimer un manga" << endl;
    cout << "4. Ajouter un personnage" << endl;
    cout << "5. Supprimer un personnage" << endl;
    cout << "0. Retour" << endl;
    cout << "Choix : ";
    if (!(cin >> choix)) { nettoyerCin(); return; }
    nettoyerCin();

    if (choix == 1) {
        Manga m;
        int id, ch;
        double sc;
        string s;
        cout << "ID unique : ";
        if (!(cin >> id)) { nettoyerCin(); return; }
        nettoyerCin();
        m.setId(id);
        cout << "Titre : "; getline(cin, s); m.setTitre(s);
        cout << "Auteur : "; getline(cin, s); m.setAuteur(s);
        cout << "Statut : "; getline(cin, s); m.setStatut(s);
        cout << "Chapitres (-1 si inconnu) : ";
        if (cin >> ch) m.setChapitres(ch); else { nettoyerCin(); m.setChapitres(-1); }
        cout << "Score : ";
        if (cin >> sc) m.setScore(sc); else { nettoyerCin(); m.setScore(0.0); }
        nettoyerCin();
        cout << "Synopsis : "; getline(cin, s); m.setSynopsis(s);
        if (bibliotheque.ajouterManga(m)) {
            cout << "Manga ajoute en memoire (pensez a sauvegarder)." << endl;
        }
    } else if (choix == 2) {
        int id;
        cout << "ID du manga a modifier : ";
        if (!(cin >> id)) { nettoyerCin(); return; }
        nettoyerCin();
        const Manga* existant = bibliotheque.trouverParId(id);
        if (!existant) { cout << "Manga introuvable." << endl; return; }
        Manga copie = *existant;
        string s;
        cout << "Nouveau titre (Entree pour conserver '" << copie.getTitre() << "') : ";
        getline(cin, s);
        if (!s.empty()) copie.setTitre(s);
        cout << "Nouveau score (-1 pour conserver " << copie.getScore() << ") : ";
        double sc;
        if (cin >> sc && sc >= 0.0) copie.setScore(sc);
        nettoyerCin();
        if (bibliotheque.modifierManga(id, copie)) cout << "Manga modifie." << endl;
    } else if (choix == 3) {
        int id;
        char conf;
        cout << "ID du manga a supprimer : ";
        if (!(cin >> id)) { nettoyerCin(); return; }
        cout << "Confirmer la suppression (o/n) ? ";
        cin >> conf;
        if (conf == 'o' || conf == 'O') bibliotheque.supprimer(id);
        else cout << "Suppression annulee." << endl;
    } else if (choix == 4) {
        int mangaId, pId;
        string s;
        cout << "ID du manga : ";
        if (!(cin >> mangaId)) { nettoyerCin(); return; }
        cout << "ID du personnage : ";
        if (!(cin >> pId)) { nettoyerCin(); return; }
        nettoyerCin();
        Character p;
        p.id = pId;
        cout << "Nom : "; getline(cin, s); p.name = s;
        cout << "Role : "; getline(cin, s); p.role = s;
        cout << "Description : "; getline(cin, s); p.description = s;
        if (bibliotheque.ajouterPersonnage(mangaId, p)) cout << "Personnage ajoute." << endl;
        else cout << "Echec de l'ajout." << endl;
    } else if (choix == 5) {
        int mangaId, pId;
        cout << "ID du manga : ";
        if (!(cin >> mangaId)) { nettoyerCin(); return; }
        cout << "ID du personnage : ";
        if (!(cin >> pId)) { nettoyerCin(); return; }
        if (bibliotheque.supprimerPersonnage(mangaId, pId)) cout << "Personnage supprime." << endl;
        else cout << "Introuvable." << endl;
    }
}

void Application::menuParametres() {
    int choix;
    cout << "\n--- PARAMETRES ---" << endl;
    cout << "1. Disposition menu : " << (modeCompact ? "Compacte (horizontale)" : "Complete (verticale)") << " (basculer)" << endl;
    cout << "2. Volume global (" << volumeGlobal << "%)" << endl;
    cout << "3. Effacer l'ecran" << endl;
    cout << "4. Info plein ecran (limite console)" << endl;
    cout << "0. Retour" << endl;
    cout << "Choix : ";
    if (!(cin >> choix)) { nettoyerCin(); return; }
    if (choix == 1) modeCompact = !modeCompact;
    else if (choix == 2) {
        int v;
        cout << "Volume global (0-100) : ";
        if (cin >> v) volumeGlobal = clamp(v, 0, 100);
        else nettoyerCin();
    } else if (choix == 3) effacerEcran();
    else if (choix == 4) {
        cout << "En mode console, le plein ecran depend du terminal (ex: Alt+Entree ou F11) et non du C++ standard." << endl;
    }
}

void Application::lancer() {
    if (!bibliotheque.chargerDepuisFichier(fichierJson)) {
        cout << "Attention : chargement impossible (mode degrade)." << endl;
    }

    int choix;
    do {
        afficherMenu();
        if (!(cin >> choix)) {
            nettoyerCin();
            cout << "Veuillez saisir un nombre valide." << endl;
            continue;
        }
        switch (choix) {
            case 1: bibliotheque.afficherTous(); break;
            case 2: menuRecherche(); break;
            case 3: bibliotheque.afficherTop(5); break;
            case 4: menuTri(); break;
            case 5: menuDetailsEtMedias(); break;
            case 6: menuCrud(); break;
            case 7: menuParametres(); break;
            case 8:
                if (bibliotheque.sauvegarderVersFichier(fichierJson)) cout << "Sauvegarde reussie." << endl;
                break;
            case 0:
                if (bibliotheque.sauvegarderVersFichier(fichierJson)) cout << "Donnees sauvegardees." << endl;
                cout << "Fermeture de Manga Manager." << endl;
                break;
            default: cout << "Choix invalide." << endl;
        }
    } while (choix != 0);
}
