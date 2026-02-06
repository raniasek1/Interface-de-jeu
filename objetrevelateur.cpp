// fichier: objetrevelateur.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Implementation de ObjetRevelateur qui fait patrtie de la chaine Objet
// concu pour la gestion d'objets interactifs de chaque salle

#include "objetrevelateur.h"
#include "salle.h"

namespace Model {

ObjetRevelateur::ObjetRevelateur(const std::string& nom,
                                 const std::string& description,
                                 const std::vector<std::string>& motsCles,
                                 const std::string& messageUtilisation,
                                 std::unique_ptr<ObjetInteractif> objetRevele)
    : ObjetInteractif(nom, description, motsCles),
    messageUtilisation_(messageUtilisation),
    objetRevele_(std::move(objetRevele)),
    utilise_(false) {}

std::string ObjetRevelateur::utiliser(Salle* salleCourante) {
    if (utilise_) {
        return "Cet objet a deja ete utilise.";
    }

    utilise_ = true;

    if (salleCourante && objetRevele_) {
        salleCourante->ajouterObjet(std::move(objetRevele_));
    }

    return messageUtilisation_;
}

} // namespace Model
