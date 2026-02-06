// Remarque tres importante : J'ai fait beaucoup de changement sur la logique de mon jeu et sur le code du Livrable 1 aussi.
//J'espere que je j'ai corrige les anciennes erreurs/imperfections meme si j'ai pas encore eu de feedback.
#include <QApplication>
#include "mainwindow.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Vue::MainWindow w;  // namespace Vue
    w.show();
    return a.exec();
}
