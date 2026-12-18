#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include<QDebug>
#include <QSettings>
#include <QCoreApplication>
#include <QStandardPaths>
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
    void useDefaultLocation();
    void saveLocation(const QString &path);
    void createSchema(QSqlDatabase &db);

    QSettings *settings = new QSettings("alialkorsani", "cashier");

};



#endif // DATABASE_H
