// fichier: objetinteractif.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Implementation de la classe ObjetInteractif qui fait patrtie de la chaine Objet
// concu pour la gestion d'objets interactifs de chaque salle

#include "objetinteractif.h"
#include <algorithm>

namespace Model {

ObjetInteractif::ObjetInteractif(const std::string& nom,
                                 const std::string& description,
                                 const std::vector<std::string>& motsCles)
    : nom_(nom), description_(description), motsCles_(motsCles) {}

bool ObjetInteractif::correspondMotCle(const std::string& recherche) const {
    std::string rechercheLower = recherche;
    std::transform(rechercheLower.begin(), rechercheLower.end(),
                   rechercheLower.begin(), ::tolower);

    for (const auto& motCle : motsCles_) {
        std::string motCleLower = motCle;
        std::transform(motCleLower.begin(), motCleLower.end(),
                       motCleLower.begin(), ::tolower);

        if (rechercheLower.find(motCleLower) != std::string::npos) {
            return true;
        }
    }
    return false;
}

} // namespace Model
