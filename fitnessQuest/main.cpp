#include "ExerciseBlockWidget.h"
#include "mainwindow.h"
#include <QApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("FitnessQuest");   // bepaalt de map waarin de gebruikers worden bewaard

    fq::MainWindow w;
    w.show();

    return app.exec();
}
