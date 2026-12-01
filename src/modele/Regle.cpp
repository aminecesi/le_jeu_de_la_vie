#include "Regle.h"

#include <stdexcept>
#include <string>

RegleNaissanceSurvie::RegleNaissanceSurvie(const std::vector<int>& naissances,
                                           const std::vector<int>& survies)
    : naissances_(versMasque(naissances)), survies_(versMasque(survies)) {}

bool RegleNaissanceSurvie::nait(int nbVoisinsVivants) const {
    return contient(naissances_, nbVoisinsVivants);
}

bool RegleNaissanceSurvie::survit(int nbVoisinsVivants) const {
    return contient(survies_, nbVoisinsVivants);
}

std::string RegleNaissanceSurvie::nom() const {
    std::string resultat = "B";
    for (int n = 0; n <= 8; ++n) {
        if (naissances_.test(n)) resultat += std::to_string(n);
    }
    resultat += "/S";
    for (int n = 0; n <= 8; ++n) {
        if (survies_.test(n)) resultat += std::to_string(n);
    }
    return resultat;
}

std::bitset<9> RegleNaissanceSurvie::versMasque(const std::vector<int>& nombres) {
    std::bitset<9> masque;
    for (int n : nombres) {
        if (n < 0 || n > 8) {
            throw std::invalid_argument("Nombre de voisines invalide dans une regle : " + std::to_string(n));
        }
        masque.set(n);
    }
    return masque;
}

bool RegleNaissanceSurvie::contient(const std::bitset<9>& masque, int n) {
    return n >= 0 && n <= 8 && masque.test(static_cast<std::size_t>(n));
}
