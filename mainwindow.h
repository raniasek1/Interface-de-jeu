// fichier: mainwindow.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Interface Qt Livrable 2 avec commandes use/regarder

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#pragma once
#include "jeu.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace Vue {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onBoutonNordClique();
    void onBoutonSudClique();
    void onBoutonEstClique();
    void onBoutonOuestClique();
    void onCommandeSaisie();
    void onCommandeRegarder();
    void onRecommencer();
    void onQuitter();

private:
    Ui::MainWindow *ui;
    Model::Jeu jeu_;

    void afficherBanniere();
    void afficherSalle();
    void afficherAide();
    void mettreAJourAffichage();
    void traiterDirection(const std::string& direction);
    void traiterCommande(const std::string& commande);
    void traiterRegarder(const std::string& objetRecherche);
    void traiterUtiliser(const std::string& objetRecherche);
};

} // namespace Vue

#endif // MAINWINDOW_H
