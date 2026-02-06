// fichier: objetsimple.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Implementation de la classe ObjetSimple qui fait partie de la chaine Objet du livrable 2 avec toutes ses fonctionalites.

#include "objetsimple.h"

namespace Model {

ObjetSimple::ObjetSimple(const std::string& nom,
                         const std::string& description,
                         const std::vector<std::string>& motsCles,
                         const std::string& messageUtilisation)
    : ObjetInteractif(nom, description, motsCles),
    messageUtilisation_(messageUtilisation) {}

std::string ObjetSimple::utiliser(Salle* salleCourante) {
    return messageUtilisation_;
}

} // namespace Model
