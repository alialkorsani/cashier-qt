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
#include <QSqlQuery>
#include <QSqlError>
using namespace std;


class Printer : public QObject
{
    Q_OBJECT
public:
    explicit Printer(QObject *parent = nullptr);
    ~Printer();

    static Printer *getInstance();
    static Printer *printer_provider(QQmlEngine *engine, QJSEngine *scriptEngine);


    Q_INVOKABLE void connectToPrinter(const QString &ipAddress, quint16 port);

    void disconnectFromPrinter();


signals:

public slots:
    void print(const int &id);
    void handleSocketError(QAbstractSocket::SocketError error);

private:

    static Printer *instance;
    QTcpSocket *m_tcpSocket =new QTcpSocket(this);
    QTcpSocket *printer1 =new QTcpSocket(this);
    QTcpSocket *printer2 =new QTcpSocket(this);
    QByteArray convertImageToBitImage(QImage image);
};


#endif // PRINTER_H
