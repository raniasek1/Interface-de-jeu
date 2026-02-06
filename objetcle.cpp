// fichier: objetcle.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Implementation de ObjetCle qui fait patrtie de la chaine Objet
// concu pour la gestion d'objets interactifs de chaque salle

#include "objetcle.h"
#include "salle.h"

namespace Model {

ObjetCle::ObjetCle(const std::string& nom,
                   const std::string& description,
                   const std::vector<std::string>& motsCles,
                   const std::string& messageUtilisation,
                   Salle* salleCible,
                   const std::string& direction)
    : ObjetInteractif(nom, description, motsCles),
    messageUtilisation_(messageUtilisation),
    salleCible_(salleCible),
    direction_(direction),
    utilise_(false) {}

std::string ObjetCle::utiliser(Salle* salleCourante) {
    if (utilise_) {
        return "Cet objet a deja ete utilise.";
    }

    utilise_ = true;

    if (salleCourante && salleCible_) {
        salleCourante->ajouterSortie(direction_, salleCible_);

        std::string directionInverse;
        if (direction_ == "nord") directionInverse = "sud";
        else if (direction_ == "sud") directionInverse = "nord";
        else if (direction_ == "est") directionInverse = "ouest";
        else if (direction_ == "ouest") directionInverse = "est";

        if (!directionInverse.empty()) {
            salleCible_->ajouterSortie(directionInverse, salleCourante);
        }
    }

    return messageUtilisation_;
}

} // namespace Model
