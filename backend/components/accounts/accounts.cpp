#include "accounts.h"
#include "passwordhash.h"

Accounts::Accounts(QObject *parent)
    : QObject{parent}
{
    setCurrentUser(settings->value("currentUser").toMap());

    QSqlQuery query;
    if (query.exec("SELECT COUNT(*) FROM users") && query.next())
        m_needsSetup = query.value(0).toInt() == 0;
    else
        qWarning() << "query error" << query.lastError().text();

    // A saved session is meaningless in a database that has no users yet.
    if (m_needsSetup)
        logout();
}

QVariantMap Accounts::currentUser() const
{
    return m_currentUser;
}

void Accounts::setCurrentUser(const QVariantMap &newCurrentUser)
{
    m_currentUser = newCurrentUser;
    settings->setValue("currentUser", m_currentUser);
    emit currentUserChanged();
}

bool Accounts::needsSetup() const
{
    return m_needsSetup;
}

bool Accounts::login(const QString &username, const QString &password)
{
    QSqlQuery query;
    query.prepare("SELECT id, name, role, password FROM users WHERE username=:username");
    query.bindValue(":username", username.trimmed());

    if (!query.exec()) {
        qWarning() << "query error" << query.lastError().text();
        return false;
    }
    if (!query.next() || !PasswordHash::verify(password, query.value(3).toString()))
        return false;

    setCurrentUser({{"id", query.value(0).toInt()},
                    {"name", query.value(1).toString()},
                    {"role", query.value(2).toString()}});
    return true;
}

bool Accounts::createAdmin(const QString &username, const QString &password)
{
    const QString name = username.trimmed();
    if (!m_needsSetup || name.isEmpty() || password.size() < minPasswordLength)
        return false;

    QSqlQuery query;
    query.prepare("INSERT INTO users (name, username, password, role) "
                  "VALUES (:name, :username, :password, 'admin')");
    query.bindValue(":name", name);
    query.bindValue(":username", name);
    query.bindValue(":password", PasswordHash::create(password));

    if (!query.exec()) {
        qWarning() << "insert error" << query.lastError().text();
        return false;
    }

    m_needsSetup = false;
    emit needsSetupChanged();
    return login(name, password);
}

void Accounts::logout()
{
    setCurrentUser({});
}
