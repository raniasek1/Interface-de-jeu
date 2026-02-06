// fichier: salle.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Implementation de la classe Salle avec la gestion d'objets dans la salle + gestion des interactions dans le jeu

#include "salle.h"
#include "objetinteractif.h"

namespace Model {

int Salle::nombreInstances_ = 0;

Salle::Salle(const std::string& nom, const std::string& description)
    : nom_(nom), description_(description) {
    nombreInstances_++;
}

Salle::~Salle() {
    nombreInstances_--;
}

void Salle::ajouterSortie(const std::string& direction, Salle* salle) {
    sorties_[direction] = salle;
}

Salle* Salle::getSalleDirection(const std::string& direction) const {
    auto it = sorties_.find(direction);
    return (it != sorties_.end()) ? it->second : nullptr;
}

bool Salle::aSortie(const std::string& direction) const {
    return sorties_.find(direction) != sorties_.end();
}

void Salle::ajouterObjet(std::unique_ptr<ObjetInteractif> objet) {
    objets_.push_back(std::move(objet));
}
// recherche d'un objet (pointeur vers ObjetInteractif dans la salle)
ObjetInteractif* Salle::trouverObjet(const std::string& recherche) const {
    for (const auto& objet : objets_) {
        if (objet->correspondMotCle(recherche)) {
            return objet.get();
        }
    }
    return nullptr;
}

} // namespace Model
