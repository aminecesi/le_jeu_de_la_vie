#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "io/AffichageConsole.h"
#include "io/LecteurFichier.h"
#include "modele/Jeu.h"
#include "../tests/TestsUnitaires.h"
#ifdef AVEC_SFML
#include "io/AffichageGraphique.h"
#endif

namespace {
// Convertit un argument en entier ; lève std::invalid_argument sinon.
int lireEntier(const std::string& texte) {
    std::size_t lus = 0;
    int valeur = 0;
    try { valeur = std::stoi(texte, &lus); } catch (const std::exception&) { lus = 0; }
    if (lus == 0 || lus != texte.size()) throw std::invalid_argument("argument invalide : " + texte);
    return valeur;
}

void afficherUsage() {
    std::cerr << "Usage :\n"
              << "  jeu_de_la_vie <fichier> console <n> [--torique]\n"
              << "  jeu_de_la_vie <fichier> graphique [n] [--torique]\n"
              << "  jeu_de_la_vie --tests\n";
}
}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--tests") {
        return lancerTestsUnitaires() == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    if (argc < 3) { afficherUsage(); return EXIT_FAILURE; }
    try {
        const std::string chemin = argv[1];
        const std::string mode = argv[2];
        int n = 0;  // 0 = pas de limite (graphique uniquement)
        bool torique = false;
        for (int i = 3; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--torique") torique = true;
            else n = lireEntier(arg);
        }
        if ((mode != "console" && mode != "graphique") || n < 0 || (mode == "console" && n == 0)) {
            afficherUsage();
            return EXIT_FAILURE;
        }

        Grille grille = LecteurFichier().lire(chemin, torique);
        Jeu jeu(std::move(grille), std::make_unique<RegleConway>(), n);

        if (mode == "console") {
            const std::string dossier = std::filesystem::path(chemin).stem().string() + "_out";
            std::filesystem::create_directories(dossier);
            AffichageConsole console(dossier);
            jeu.ajouterAffichage(console);
            jeu.executer();
            std::cout << jeu.getIteration() << " iteration(s) ecrite(s) dans " << dossier << "/\n";
        } else {
#ifdef AVEC_SFML
            AffichageGraphique graphique(10, 100);
            jeu.ajouterAffichage(graphique);
            graphique.lancer(jeu);
#else
            throw std::runtime_error("Programme compile sans SFML : mode graphique indisponible");
#endif
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
