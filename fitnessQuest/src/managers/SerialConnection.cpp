#include "SerialConnection.h"
#include <QSerialPortInfo>

namespace fq {

SerialConnection::SerialConnection(QObject *parent) : QObject(parent) {}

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