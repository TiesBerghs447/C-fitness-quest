#ifndef SERIALCONNECTION_H
#define SERIALCONNECTION_H

#include <QObject>
#include <QSerialPort>
#include <QString>

namespace fq {

// Vereiste 59: project that communicates (e.g. UART, BT) with hardware
// Deze klasse praat via UART (115200 baud) met het PSoC 6-bord, dat als virtuele COM-poort verschijnt.
class SerialConnection : public QObject {
    Q_OBJECT
public:
    explicit SerialConnection(QObject *parent = nullptr);
    ~SerialConnection() override;    // laat het bord weten dat de app stopt

    bool connectToBoard();           // zoekt de KitProg-poort en opent die
    bool isConnected() const;
    void send(const QString &command);

private:
    QSerialPort port;
};

}

#endif // SERIALCONNECTION_H