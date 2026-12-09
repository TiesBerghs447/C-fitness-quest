// mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"

namespace fq
{
// Vereiste 41: dynamic memory allocation (new)
// De gegenereerde UI wordt met new op de heap aangemaakt. Hij moet blijven bestaan zolang het
// venster open is, dus een lokale variabele zou te vroeg verdwijnen.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

// Vereiste 24: at least 2 destructors
// De destructor ruimt de UI op die in de constructor is aangemaakt.
// Vereiste 42: dynamic memory removing (delete or kill children)
// delete ui geeft het geheugen vrij dat met new is gereserveerd. Zonder deze regel lekt het geheugen.
MainWindow::~MainWindow()
{
    delete ui;
}
}