#include "mainwindow.h"
#include <QApplication>
#include <QSurfaceFormat>

// Vereiste 11: clean main (i.e. nothing in the main that should be in a class)
// main maakt alleen de QApplication en het hoofdvenster aan en start de event loop. Alle logica zit in klassen.
int main(int argc, char *argv[])
{
    // De body map gebruikt OpenGL 3.3 (shaders met #version 330). Dit moet voor de QApplication
    // gezet worden. setSamples(4) maakt de randen van het 3D-model glad (anti-aliasing).
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);
    app.setApplicationName("FitnessQuest");   // bepaalt de map waarin de gebruikers worden bewaard

    fq::MainWindow w;
    w.show();

    return app.exec();
}
