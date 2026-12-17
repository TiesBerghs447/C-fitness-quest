#include "SerialConnection.h"
#include <QSerialPortInfo>

namespace fq {

SerialConnection::SerialConnection(QObject *parent) : QObject(parent)
{
    // Wordt de USB-kabel losgetrokken, dan sluiten we de poort. De hartslag in MainWindow
    // ziet dan isConnected() == false en verbindt opnieuw zodra het bord terug is.
    connect(&port, &QSerialPort::errorOccurred, this, [this](QSerialPort::SerialPortError error) {
        if (error == QSerialPort::ResourceError)
        {
            port.close();
        }
    });
}

// Vereiste 24: at least 2 destructors
// Bij het afsluiten van de app sturen we "BYE", zodat het bord meteen "Niet gestart" toont
// in plaats van 5 seconden te wachten. Daarna sluit de poort vanzelf (member port wordt opgeruimd).
SerialConnection::~SerialConnection()
{
    send("BYE");
    port.waitForBytesWritten(200);
}

bool SerialConnection::connectToBoard()
{
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        if (info.description().contains("KitProg", Qt::CaseInsensitive)) {
            port.setPort(info);
            port.setBaudRate(QSerialPort::Baud115200);
            return port.open(QIODevice::WriteOnly);
        }
    }
    return false; // geen bord: de app werkt gewoon door
}

bool SerialConnection::isConnected() const
{
    return port.isOpen();
}

void SerialConnection::send(const QString &command)
{
    if (!port.isOpen()) return;
    port.write((command + "\n").toUtf8());
}

}