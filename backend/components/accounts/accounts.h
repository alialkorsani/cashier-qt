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
   Q_PROPERTY(bool needsSetup READ needsSetup NOTIFY needsSetupChanged)

    QVariantMap currentUser() const;
    void setCurrentUser(const QVariantMap &newCurrentUser);

    // True until the first account exists; the login screen then creates the admin.
    bool needsSetup() const;



signals:

    void currentUserChanged();
    void needsSetupChanged();

public slots:
    bool login(const QString &username, const QString &password);
    bool createAdmin(const QString &username, const QString &password);
    void logout();
private:
    static constexpr int minPasswordLength = 8;

    QVariantMap m_currentUser;
    bool m_needsSetup = false;
    QSettings *settings=new QSettings("alialkorsani", "cashier");

};

#endif // ACCOUNTS_H
