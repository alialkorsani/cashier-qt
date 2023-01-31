#ifndef SETTINGS_H
#define SETTINGS_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QQmlEngine>
#include <QJSEngine>
class Settings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString dayEndsAt READ dayEndsAt WRITE setDayEndsAt NOTIFY dayEndsAtChanged)

public:
    explicit Settings(QObject *parent = nullptr);
    ~Settings(){}

    static Settings *getInstance();
   static Settings *settings_provider(QQmlEngine *engine, QJSEngine *scriptEngine);

     QString &dayEndsAt() ;
    void setDayEndsAt( QString &newDayEndsAt);

signals:

    void dayEndsAtChanged();

private:
    static Settings *instance;


    QString m_dayEndsAt;
};

#endif // SETTINGS_H
