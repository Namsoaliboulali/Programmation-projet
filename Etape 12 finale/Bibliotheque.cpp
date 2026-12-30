#include "Bibliotheque.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <filesystem>
#include <cctype>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;
namespace fs = std::filesystem;

namespace {

string toLowerAscii(const string& s) {
    string out = s;
    for (char& c : out) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

string lireTexte(const json& obj, const string& cle) {
    if (obj.contains(cle) && obj[cle].is_string()) {
        return obj[cle].get<string>();
    }
    return "";
}

int lireEntier(const json& obj, const string& cle, int defaut = -1) {
    if (obj.contains(cle) && obj[cle].is_number_integer()) {
        return obj[cle].get<int>();
    }
    return defaut;
}

double lireScore(const json& obj) {
    if (obj.contains("score") && obj["score"].is_number()) {
        return obj["score"].get<double>();
    }
    return 0.0;
}

vector<string> lireListeTextes(const json& obj, const string& cle) {
    vector<string> res;
    if (obj.contains(cle) && obj[cle].is_array()) {
        for (const auto& el : obj[cle]) {
            if (el.is_string()) {
                res.push_back(el.get<string>());
            }
        }
    }
    return res;
}

Manga convertirManga(const json& item) {
    Manga manga;
    manga.setId(lireEntier(item, "mal_id", 0));
    manga.setTitre(lireTexte(item, "title"));
    manga.setTitreOriginal(lireTexte(item, "title_original"));
    manga.setChapitres(lireEntier(item, "chapters", -1));
    manga.setScore(lireScore(item));
    manga.setSynopsis(lireTexte(item, "synopsis"));
    manga.setAuteur(lireTexte(item, "author"));
    manga.setDate(lireTexte(item, "date"));
    manga.setStatut(lireTexte(item, "status"));
    manga.setTitresAlternatifs(lireListeTextes(item, "alternative_titles"));
    manga.setGenres(lireListeTextes(item, "genres"));

    Media media;
    if (item.contains("media") && item["media"].is_object()) {
        const auto& m = item["media"];
        media.cover = lireTexte(m, "cover");
        media.trailer = lireTexte(m, "trailer");
        if (m.contains("audio") && m["audio"].is_object()) {
            const auto& a = m["audio"];
            media.audio = lireTexte(a, "file");
            if (a.contains("enabled") && a["enabled"].is_boolean()) {
                media.audioEnabled = a["enabled"].get<bool>();
            }
            if (a.contains("volume") && a["volume"].is_number_integer()) {
                media.audioVolume = clamp(a["volume"].get<int>(), 0, 100);
            }
        } else {
            media.audio = lireTexte(m, "audio");
        }
    }
    manga.setMedia(media);

    vector<Character> persos;
    if (item.contains("characters") && item["characters"].is_array()) {
        int autoId = 1;
        for (const auto& el : item["characters"]) {
            if (!el.is_object()) continue;
            Character p;
            p.id = lireEntier(el, "id", autoId++);
            p.name = lireTexte(el, "name");
            p.age = lireEntier(el, "age", -1);
            p.role = lireTexte(el, "role");
            p.description = lireTexte(el, "description");
            p.abilities = lireListeTextes(el, "abilities");
            p.image = lireTexte(el, "image");
            persos.push_back(p);
        }
    }
    manga.setCharacters(persos);
    return manga;
}

json mangaVersJson(const Manga& manga) {
    json persosJson = json::array();
    for (const auto& p : manga.getCharacters()) {
        json pj;
        pj["id"] = p.id;
        pj["name"] = p.name;
        pj["age"] = (p.age == -1) ? json(nullptr) : json(p.age);
        pj["role"] = p.role;
        pj["description"] = p.description;
        pj["abilities"] = p.abilities;
        pj["image"] = p.image;
        persosJson.push_back(pj);
    }

    const Media& m = manga.getMedia();
    json j;
    j["mal_id"] = manga.getId();
    j["title"] = manga.getTitre();
    j["title_original"] = manga.getTitreOriginal();
    j["alternative_titles"] = manga.getTitresAlternatifs();
    j["chapters"] = (manga.getChapitres() == -1) ? json(nullptr) : json(manga.getChapitres());
    j["score"] = manga.getScore();
    j["synopsis"] = manga.getSynopsis();
    j["genres"] = manga.getGenres();
    j["author"] = manga.getAuteur();
    j["date"] = manga.getDate();
    j["status"] = manga.getStatut();
    j["media"] = {
        {"cover", m.cover},
        {"trailer", m.trailer},
        {"audio", {
            {"file", m.audio},
            {"enabled", m.audioEnabled},
            {"volume", m.audioVolume}
        }}
    };
    j["characters"] = persosJson;
    return j;
}

} // namespace

bool BibliothequeMangas::chargerDepuisFichier(const string& chemin) {
    ifstream fichier(chemin);
    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir " << chemin << endl;
        return false;
    }

    try {
        json donnees;
        fichier >> donnees;
        if (!donnees.is_object() || !donnees.contains("data") || !donnees["data"].is_array()) {
            cerr << "Structure JSON invalide." << endl;
            return false;
        }

        mangas.clear();
        for (const auto& item : donnees["data"]) {
            if (!item.is_object()) continue;
            if (!item.contains("mal_id") || !item["mal_id"].is_number_integer() ||
                !item.contains("title") || !item["title"].is_string()) {
                continue;
            }
            Manga m = convertirManga(item);
            if (existeId(m.getId())) {
                cerr << "Avertissement : ID duplique ignore (" << m.getId() << ")." << endl;
                continue;
            }
            mangas.push_back(std::move(m));
        }

        cout << mangas.size() << " manga(s) charge(s)." << endl;
        return true;
    } catch (const json::exception& e) {
        cerr << "Erreur JSON : " << e.what() << endl;
        return false;
    }
}

bool BibliothequeMangas::sauvegarderVersFichier(const string& chemin) const {
    json racine;
    racine["data"] = json::array();
    for (const auto& m : mangas) {
        racine["data"].push_back(mangaVersJson(m));
    }

    const string tempPath = chemin + ".tmp";
    {
        ofstream out(tempPath, ios::trunc);
        if (!out.is_open()) {
            cerr << "Erreur : impossible de creer le fichier temporaire " << tempPath << endl;
            return false;
        }
        out << racine.dump(2) << endl;
        out.flush();
        if (!out.good()) {
            cerr << "Erreur d'ecriture sur le disque (sauvegarde annulee)." << endl;
            error_code ec;
            fs::remove(tempPath, ec);
            return false;
        }
    }

    error_code ec;
    fs::path cible(chemin);
    fs::path tmp(tempPath);
    if (fs::exists(cible, ec)) {
        fs::remove(cible, ec);
    }
    fs::rename(tmp, cible, ec);
    if (ec) {
        cerr << "Erreur lors du remplacement de " << chemin << " : " << ec.message() << endl;
        return false;
    }
    return true;
}

bool BibliothequeMangas::existeId(int id) const {
    return trouverParId(id) != nullptr;
}

bool BibliothequeMangas::ajouterManga(const Manga& manga) {
    if (existeId(manga.getId())) {
        cout << "Erreur : l'ID " << manga.getId() << " existe deja." << endl;
        return false;
    }
    mangas.push_back(manga);
    return true;
}

bool BibliothequeMangas::modifierManga(int id, const Manga& nouveauManga) {
    Manga* cible = trouverParIdMutable(id);
    if (!cible) return false;
    if (nouveauManga.getId() != id && existeId(nouveauManga.getId())) {
        cout << "Erreur : le nouvel ID " << nouveauManga.getId() << " est deja utilise." << endl;
        return false;
    }
    *cible = nouveauManga;
    return true;
}

bool BibliothequeMangas::supprimer(int id) {
    auto it = remove_if(mangas.begin(), mangas.end(),
                        [id](const Manga& m) { return m.getId() == id; });
    if (it == mangas.end()) {
        cout << "Manga introuvable." << endl;
        return false;
    }
    mangas.erase(it, mangas.end());
    cout << "Manga supprime de la memoire." << endl;
    return true;
}

bool BibliothequeMangas::ajouterPersonnage(int mangaId, const Character& p) {
    Manga* m = trouverParIdMutable(mangaId);
    if (!m) return false;
    auto& liste = m->getCharactersMutable();
    for (const auto& existing : liste) {
        if (existing.id == p.id) {
            cout << "Erreur : ID personnage deja present dans ce manga." << endl;
            return false;
        }
    }
    liste.push_back(p);
    return true;
}

bool BibliothequeMangas::modifierPersonnage(int mangaId, int persoId, const Character& p) {
    Manga* m = trouverParIdMutable(mangaId);
    if (!m) return false;
    for (auto& existing : m->getCharactersMutable()) {
        if (existing.id == persoId) {
            existing = p;
            return true;
        }
    }
    return false;
}

bool BibliothequeMangas::supprimerPersonnage(int mangaId, int persoId) {
    Manga* m = trouverParIdMutable(mangaId);
    if (!m) return false;
    auto& liste = m->getCharactersMutable();
    auto it = remove_if(liste.begin(), liste.end(),
                        [persoId](const Character& p) { return p.id == persoId; });
    if (it == liste.end()) return false;
    liste.erase(it, liste.end());
    return true;
}

void BibliothequeMangas::afficherResumeListe(const vector<const Manga*>& liste) const {
    if (liste.empty()) {
        cout << "Aucun manga a afficher." << endl;
        return;
    }
    for (const Manga* m : liste) {
        cout << "\n-----------------------------" << endl;
        cout << "ID : " << m->getId() << " | Titre : " << m->getTitre() << endl;
        cout << "Chapitres : " << (m->getChapitres() == -1 ? "Inconnu" : to_string(m->getChapitres()))
             << " | Score : " << m->getScore() << endl;
        cout << "Auteur : " << m->getAuteur() << " | Statut : " << m->getStatut() << endl;
    }
}

void BibliothequeMangas::afficherTous() const {
    vector<const Manga*> refs;
    refs.reserve(mangas.size());
    for (const auto& m : mangas) refs.push_back(&m);
    afficherResumeListe(refs);
}

void BibliothequeMangas::afficherTop(int n) const {
    vector<const Manga*> refs;
    refs.reserve(mangas.size());
    for (const auto& m : mangas) refs.push_back(&m);
    sort(refs.begin(), refs.end(), [](const Manga* a, const Manga* b) {
        if (a->getScore() != b->getScore()) return a->getScore() > b->getScore();
        return a->getTitre() < b->getTitre();
    });
    int limite = min<int>(n, static_cast<int>(refs.size()));
    vector<const Manga*> top(refs.begin(), refs.begin() + limite);
    afficherResumeListe(top);
}

void BibliothequeMangas::afficherDetails(const Manga& manga) const {
    cout << "\n========== DETAILS DU MANGA ==========" << endl;
    cout << "ID : " << manga.getId() << endl;
    cout << "Titre : " << manga.getTitre() << endl;
    cout << "Titre original : " << manga.getTitreOriginal() << endl;
    cout << "Chapitres : " << (manga.getChapitres() == -1 ? "Inconnu" : to_string(manga.getChapitres())) << endl;
    cout << "Score : " << manga.getScore() << endl;
    cout << "Auteur : " << manga.getAuteur() << endl;
    cout << "Date : " << manga.getDate() << endl;
    cout << "Statut : " << manga.getStatut() << endl;
    cout << "\nSynopsis : " << manga.getSynopsis() << endl;

    cout << "\nGenres : ";
    for (size_t i = 0; i < manga.getGenres().size(); ++i) {
        if (i > 0) cout << ", ";
        cout << manga.getGenres()[i];
    }
    cout << endl;

    const Media& media = manga.getMedia();
    cout << "\nMedia : cover=" << media.cover
         << " | trailer=" << media.trailer
         << " | audio=" << media.audio
         << " (" << (media.audioEnabled ? "ON" : "OFF") << ", vol " << media.audioVolume << "%)" << endl;

    cout << "\nPersonnages (" << manga.getCharacters().size() << ") :" << endl;
    for (const auto& p : manga.getCharacters()) {
        cout << "- [" << p.id << "] " << p.name
             << " | Role : " << p.role
             << " | Age : " << (p.age == -1 ? "Inconnu" : to_string(p.age)) << endl;
        if (!p.description.empty()) {
            cout << "  Description : " << p.description << endl;
        }
    }
    cout << "======================================" << endl;
}

const Manga* BibliothequeMangas::trouverParId(int id) const {
    for (const auto& m : mangas) {
        if (m.getId() == id) return &m;
    }
    return nullptr;
}

Manga* BibliothequeMangas::trouverParIdMutable(int id) {
    for (auto& m : mangas) {
        if (m.getId() == id) return &m;
    }
    return nullptr;
}

void BibliothequeMangas::rechercher(int id) const {
    const Manga* m = trouverParId(id);
    if (!m) {
        cout << "Manga introuvable." << endl;
        return;
    }
    afficherDetails(*m);
}

void BibliothequeMangas::rechercherParTitre(const string& motif) const {
    string cible = toLowerAscii(motif);
    vector<const Manga*> resultats;
    for (const auto& m : mangas) {
        if (toLowerAscii(m.getTitre()).find(cible) != string::npos) {
            resultats.push_back(&m);
        }
    }
    afficherResumeListe(resultats);
}

void BibliothequeMangas::rechercherPersonnageGlobal(const string& motif) const {
    string cible = toLowerAscii(motif);
    bool trouve = false;
    for (const auto& m : mangas) {
        for (const auto& p : m.getCharacters()) {
            if (toLowerAscii(p.name).find(cible) != string::npos) {
                cout << "- " << p.name << " (ID " << p.id
                     << ", Role : " << p.role
                     << ") -> Manga : " << m.getTitre() << " [ID " << m.getId() << "]" << endl;
                trouve = true;
            }
        }
    }
    if (!trouve) cout << "Aucun personnage correspondant." << endl;
}

void BibliothequeMangas::filtrer(double scoreMin, const string& genre) const {
    string genreCible = toLowerAscii(genre);
    vector<const Manga*> res;
    for (const auto& m : mangas) {
        if (m.getScore() < scoreMin) continue;
        if (!genreCible.empty()) {
            bool ok = false;
            for (const auto& g : m.getGenres()) {
                if (toLowerAscii(g).find(genreCible) != string::npos) {
                    ok = true;
                    break;
                }
            }
            if (!ok) continue;
        }
        res.push_back(&m);
    }
    afficherResumeListe(res);
}

void BibliothequeMangas::trierParId() {
    sort(mangas.begin(), mangas.end(), [](const Manga& a, const Manga& b) {
        return a.getId() < b.getId();
    });
}

void BibliothequeMangas::trierParScore() {
    sort(mangas.begin(), mangas.end(), [](const Manga& a, const Manga& b) {
        if (a.getScore() != b.getScore()) return a.getScore() > b.getScore();
        return a.getTitre() < b.getTitre();
    });
}

void BibliothequeMangas::trierParChapitres() {
    sort(mangas.begin(), mangas.end(), [](const Manga& a, const Manga& b) {
        bool aUnk = (a.getChapitres() < 0);
        bool bUnk = (b.getChapitres() < 0);
        if (aUnk != bUnk) return !aUnk;
        return a.getChapitres() > b.getChapitres();
    });
}

const vector<Manga>& BibliothequeMangas::getMangas() const {
    return mangas;
}
