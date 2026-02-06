// fichier: exceptions.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Définition des exceptions personnalisées de notre jeu. 4 exceptions en total

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#pragma once
#include <stdexcept>
#include <string>

namespace Model {

// Exception: Aucune salle n'a été créée
class AucuneSalleException : public std::runtime_error {
public:
    AucuneSalleException()
        : std::runtime_error("Erreur: Aucune salle n'a été créée dans le jeu!") {}
};

// Exception: Direction invalide
class DirectionInvalideException : public std::runtime_error {
public:
    explicit DirectionInvalideException(const std::string& direction)
        : std::runtime_error("Erreur: Direction invalide - " + direction) {}
};

// Exception: Objet non trouvé
class ObjetNonTrouveException : public std::runtime_error {
public:
    explicit ObjetNonTrouveException(const std::string& nomObjet)
        : std::runtime_error("Erreur: Objet non trouvé - " + nomObjet) {}
};

// Exception: Commande invalide
class CommandeInvalideException : public std::runtime_error {
public:
    explicit CommandeInvalideException(const std::string& commande)
        : std::runtime_error("Erreur: Commande inconnue - " + commande) {}
};

} // namespace Model

#endif // EXCEPTIONS_H
