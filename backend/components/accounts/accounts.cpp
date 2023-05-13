#include "accounts.h"

Accounts::Accounts(QObject *parent)
    : QObject{parent}
{

    QVariantMap currentUser=settings->value("currentUser").toMap();
    setCurrentUser(currentUser);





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

void Accounts::login(QString username, QString password)
{

    QSqlQuery query;
    query.prepare("SELECT * FROM users where username=:username AND password=:password");
    query.bindValue(":username",username);
    query.bindValue(":password",password);

    if(query.exec()){

        while(query.next()){
            int id= query.value( 0 ).toInt();
            QString name= query.value( 1 ).toString();
            QString role= query.value( 4 ).toString();
            QVariantMap user;

            user.insert("id",id);
            user.insert("name",name);
            user.insert("role",role);
            setCurrentUser(user);
        }


    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }
}

void Accounts::logout()
{
QVariantMap user;
setCurrentUser(user);
}
