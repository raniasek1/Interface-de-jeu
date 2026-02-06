// fichier: mainwindow.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Interface Qt Livrable 2 - Maison du Maire Marie

#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "exceptions.h"
#include "objetinteractif.h"
#include <QMessageBox>
#include <iostream>
#include <sstream>

namespace Vue {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("La Maison du Maire Marie - Les Sims 4");

    connect(ui->boutonNord, &QPushButton::clicked,
            this, &MainWindow::onBoutonNordClique);
    connect(ui->boutonSud, &QPushButton::clicked,
            this, &MainWindow::onBoutonSudClique);
    connect(ui->boutonEst, &QPushButton::clicked,
            this, &MainWindow::onBoutonEstClique);
    connect(ui->boutonOuest, &QPushButton::clicked,
            this, &MainWindow::onBoutonOuestClique);
    connect(ui->lineEditCommande, &QLineEdit::returnPressed,
            this, &MainWindow::onCommandeSaisie);

    connect(ui->actionREcommencer_2, &QAction::triggered,
            this, &MainWindow::onRecommencer);
    connect(ui->actionQuitter, &QAction::triggered,
            this, &MainWindow::onQuitter);

    try {
        jeu_.demarrer();
        afficherBanniere();
        afficherSalle();
        mettreAJourAffichage();
    } catch (const Model::AucuneSalleException& e) {
        QMessageBox::critical(this, "Erreur", e.what());
    }

    ui->lineEditCommande->setPlaceholderText("Commandes: nord/sud/est/ouest/regarder/utiliser/aide");
    ui->lineEditCommande->clear();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::afficherBanniere() {
    std::cout << "\n";
    std::cout << "===============================================================\n";
    std::cout << "                                                               \n";
    std::cout << "          LA MAISON DU MAIRE MARIE                             \n";
    std::cout << "                                                               \n";
    std::cout << "              ~ Visite Exclusive ~                             \n";
    std::cout << "         Inspire des Sims 4 - Edition 2025                    \n";
    std::cout << "                                                               \n";
    std::cout << "===============================================================\n";
    std::cout << "\n";
    std::cout << "Bienvenue dans la residence somptueuse du Maire Marie!\n";
    std::cout << "Explorez chaque piece et interagissez avec les objets...\n";
    std::cout << "\n";
    std::cout.flush();
}

void MainWindow::afficherSalle() {
    std::cout << "\n";
    std::cout << "---------------------------------------------------------------\n";
    std::cout << "  >> " << jeu_.getNomSalleActuelle() << "\n";
    std::cout << "---------------------------------------------------------------\n";
    std::cout << "\n";

    std::cout << jeu_.getDescriptionSalleActuelle() << "\n\n";

    // Afficher les objets dans la salle
    if (jeu_.getSalleActuelle()) {
        const auto& objets = jeu_.getSalleActuelle()->getObjets();
        if (!objets.empty()) {
            std::cout << "Vous remarquez :\n";
            for (const auto& objet : objets) {
                std::cout << "   - " << objet->getNom() << "\n";
            }
            std::cout << "\n";
        }
    }

    // Afficher les sorties
    auto sorties = jeu_.getSortiesDisponibles();
    if (!sorties.empty()) {
        std::cout << "Sorties disponibles:\n";
        for (const auto& [direction, nomSalle] : sorties) {
            std::string dirCap = direction;
            if (!dirCap.empty()) {
                dirCap[0] = std::toupper(dirCap[0]);
            }

            char abrev = std::toupper(direction[0]);

            std::cout << "   -> " << dirCap << " (" << abrev << "): " << nomSalle << "\n";
        }
    }
    std::cout << "\n> ";
    std::cout.flush();
}

void MainWindow::mettreAJourAffichage() {
    try {
        ui->labelSalle->setText(
            QString::fromStdString(jeu_.getNomSalleActuelle())
        );
    } catch (...) {
        // Continue
    }

    ui->boutonNord->setEnabled(jeu_.directionDisponible("nord"));
    ui->boutonSud->setEnabled(jeu_.directionDisponible("sud"));
    ui->boutonEst->setEnabled(jeu_.directionDisponible("est"));
    ui->boutonOuest->setEnabled(jeu_.directionDisponible("ouest"));
}

void MainWindow::traiterDirection(const std::string& direction) {
    if (jeu_.directionDisponible(direction)) {
        std::string dirCap = direction;
        if (!dirCap.empty()) {
            dirCap[0] = std::toupper(dirCap[0]);
        }
        std::cout << dirCap << "\n";
        std::cout << "Vous vous dirigez vers le " << dirCap << "...\n";
        std::cout.flush();

        jeu_.deplacer(direction);
        afficherSalle();
        mettreAJourAffichage();
    } else {
        std::cout << "Impossible d'aller dans cette direction.\n";
        std::cout << "Il n'y a pas de passage par la!\n\n> ";
        std::cout.flush();
        QMessageBox::warning(this, "Passage bloque",
            "Il n'y a pas de porte dans cette direction!");
    }
}

void MainWindow::traiterRegarder(const std::string& objetRecherche) {
    if (objetRecherche.empty()) {
        // "regarder" sans argument = reafficher la salle
        onCommandeRegarder();
        return;
    }

    if (!jeu_.getSalleActuelle()) {
        std::cout << "Erreur: aucune salle actuelle.\n\n> ";
        std::cout.flush();
        return;
    }

    Model::ObjetInteractif* objet = jeu_.getSalleActuelle()->trouverObjet(objetRecherche);

    if (objet) {
        std::cout << "\n--- " << objet->getNom() << " ---\n";
        std::cout << objet->getDescription() << "\n\n> ";
        std::cout.flush();
    } else {
        std::cout << "Vous ne voyez pas d'objet correspondant a '" << objetRecherche << "'.\n\n> ";
        std::cout.flush();
    }
}

void MainWindow::traiterUtiliser(const std::string& objetRecherche) {
    if (objetRecherche.empty()) {
        std::cout << "Utiliser quoi? Precisez un objet.\n";
        std::cout << "Exemple: utiliser piano\n\n> ";
        std::cout.flush();
        return;
    }

    if (!jeu_.getSalleActuelle()) {
        std::cout << "Erreur: aucune salle actuelle.\n\n> ";
        std::cout.flush();
        return;
    }

    Model::ObjetInteractif* objet = jeu_.getSalleActuelle()->trouverObjet(objetRecherche);

    if (objet) {
        if (!objet->estUtilisable()) {
            std::cout << "Cet objet a deja ete utilise.\n\n> ";
            std::cout.flush();
            return;
        }

        std::string resultat = objet->utiliser(jeu_.getSalleActuelle());
        std::cout << "\n" << resultat << "\n\n";

        // Reafficher la salle si un nouvel objet est apparu
        afficherSalle();
        mettreAJourAffichage();
    } else {
        std::cout << "Vous ne trouvez pas d'objet correspondant a '" << objetRecherche << "'.\n\n> ";
        std::cout.flush();
    }
}

void MainWindow::traiterCommande(const std::string& commande) {
    // Separer la commande du reste
    std::istringstream iss(commande);
    std::string mot;
    iss >> mot;

    // Recuperer le reste comme argument
    std::string argument;
    std::getline(iss, argument);
    // Trim leading spaces
    if (!argument.empty() && argument[0] == ' ') {
        argument = argument.substr(1);
    }

    // Navigation
    if (mot == "nord" || mot == "n") {
        traiterDirection("nord");
    }
    else if (mot == "sud" || mot == "s") {
        traiterDirection("sud");
    }
    else if (mot == "est" || mot == "e") {
        traiterDirection("est");
    }
    else if (mot == "ouest" || mot == "o") {
        traiterDirection("ouest");
    }
    // Regarder
    else if (mot == "regarder" || mot == "observer" || mot == "examiner") {
        traiterRegarder(argument);
    }
    // Utiliser
    else if (mot == "utiliser" || mot == "activer" || mot == "use") {
        traiterUtiliser(argument);
    }
    // Aide
    else if (mot == "aide" || mot == "help" || mot == "?") {
        afficherAide();
    }
    // Commande inconnue
    else if (!mot.empty()) {
        std::cout << "Commande inconnue: '" << mot << "'\n";
        std::cout << "Tapez 'aide' pour voir les commandes disponibles.\n\n> ";
        std::cout.flush();
    }
}

void MainWindow::afficherAide() {
    std::cout << "\n";
    std::cout << "AIDE - Commandes disponibles:\n";
    std::cout << "   * nord, n              : Aller au nord\n";
    std::cout << "   * sud, s               : Aller au sud\n";
    std::cout << "   * est, e               : Aller a l'est\n";
    std::cout << "   * ouest, o             : Aller a l'ouest\n";
    std::cout << "   * regarder             : Observer la piece actuelle\n";
    std::cout << "   * regarder [objet]     : Observer un objet specifique\n";
    std::cout << "   * utiliser [objet]     : Utiliser un objet\n";
    std::cout << "   * aide, help           : Afficher cette aide\n";
    std::cout << "\n";
    std::cout << "Exemples:\n";
    std::cout << "   regarder piano\n";
    std::cout << "   utiliser telephone\n";
    std::cout << "   utiliser cle jardin\n";
    std::cout << "\n> ";
    std::cout.flush();
}

void MainWindow::onBoutonNordClique() {
    std::cout << "nord\n";
    std::cout.flush();
    traiterDirection("nord");
}

void MainWindow::onBoutonSudClique() {
    std::cout << "sud\n";
    std::cout.flush();
    traiterDirection("sud");
}

void MainWindow::onBoutonEstClique() {
    std::cout << "est\n";
    std::cout.flush();
    traiterDirection("est");
}

void MainWindow::onBoutonOuestClique() {
    std::cout << "ouest\n";
    std::cout.flush();
    traiterDirection("ouest");
}

void MainWindow::onCommandeSaisie() {
    QString commande = ui->lineEditCommande->text().trimmed().toLower();
    ui->lineEditCommande->clear();

    if (!commande.isEmpty()) {
        std::cout << commande.toStdString() << "\n";
        std::cout.flush();
        traiterCommande(commande.toStdString());
    }
}

void MainWindow::onCommandeRegarder() {
    std::cout << "regarder\n";
    std::cout << "Vous observez attentivement la piece...\n";
    std::cout.flush();
    afficherSalle();
}

void MainWindow::onRecommencer() {
    jeu_.recommencer();

    std::cout << "\n\n";
    std::cout << "=============================================\n";
    std::cout << "     NOUVELLE VISITE DE LA MAISON\n";
    std::cout << "=============================================\n";
    std::cout << "\n";
    std::cout.flush();

    afficherBanniere();
    afficherSalle();
    mettreAJourAffichage();
}

void MainWindow::onQuitter() {
    std::cout << "\n";
    std::cout << "Merci d'avoir visite la maison du Maire Marie!\n";
    std::cout << "A bientot pour une nouvelle visite!\n";
    std::cout << "\n";
    std::cout.flush();
    close();
}

} // namespace Vue
