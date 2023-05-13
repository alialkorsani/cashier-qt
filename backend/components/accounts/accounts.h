#ifndef ACCOUNTS_H
#define ACCOUNTS_H

#include <QObject>
#include <QSettings>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariantMap>
#include "./Account.h"
class Accounts : public QObject
{
    Q_OBJECT
public:
    explicit Accounts(QObject *parent = nullptr);
   Q_PROPERTY(QVariantMap currentUser READ currentUser WRITE setCurrentUser NOTIFY currentUserChanged)

    QVariantMap currentUser() const;
    void setCurrentUser(const QVariantMap &newCurrentUser);



signals:

    void currentUserChanged();

public slots:
    void login(QString username,QString password);
    void logout();
private:
    QVariantMap m_currentUser;
    QSettings *settings=new QSettings("alialkorsani","cashier");

};

#endif // ACCOUNTS_H
