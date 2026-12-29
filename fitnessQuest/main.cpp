#include "mainwindow.h"
#include <QApplication>

// Vereiste 11: clean main (i.e. nothing in the main that should be in a class)
// main maakt alleen de QApplication en het hoofdvenster aan en start de event loop. Alle logica zit in klassen.
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("FitnessQuest");   // bepaalt de map waarin de gebruikers worden bewaard

    fq::MainWindow w;
    w.show();

    return app.exec();
}
