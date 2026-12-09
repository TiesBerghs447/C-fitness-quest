// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Vereiste 36: everything in one or more self-made useful namespace(s)
// Ook de UI zit in namespace fq, zodat de naam MainWindow nooit botst met andere code.
namespace fq
{
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
};
}
#endif // MAINWINDOW_H