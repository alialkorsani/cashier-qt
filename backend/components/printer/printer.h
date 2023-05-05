#ifndef PRINTER_H
#define PRINTER_H

#include <QObject>
#include <QPrinter>
#include <QTextDocument>
#include <QAbstractTextDocumentLayout>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickWindow>
#include <QQuickItem>

#include <QTextCursor>
#include <QDebug>
#include <QPrinterInfo>
#include <QTcpSocket>
#include <QHostAddress>
#include <QPainter>
#include <QBuffer>
#include <QByteArray>
#include <QImage>
#include <QThread>
using namespace std;


class Printer : public QObject
{
    Q_OBJECT
public:
    explicit Printer(QObject *parent = nullptr);
    ~Printer();

    Q_INVOKABLE void print();
    Q_INVOKABLE void connectToPrinter(const QString &ipAddress, quint16 port);
    Q_INVOKABLE void disconnectFromPrinter();
    Q_INVOKABLE void printText(const QString &text);



signals:

private slots:
    void handleSocketError(QAbstractSocket::SocketError error);

private:
 QTcpSocket *m_tcpSocket =new QTcpSocket(this);
QByteArray convertImageToBitImage(QImage image);
};


#endif // PRINTER_H
