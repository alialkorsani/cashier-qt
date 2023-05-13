#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include<QDebug>
#include <QSettings>
#include <QApplication>
#include <QFileInfo>
#include <QDir>


class Database : public QObject
{
    Q_OBJECT
public:
    explicit Database(QObject *parent = nullptr);

    void connectToDatabase();
    Q_INVOKABLE void setDatabaseUrl(QString url);

signals:


private:

    QSettings *settings = new QSettings("alialkorsani", "cashier");

};



#endif // DATABASE_H
