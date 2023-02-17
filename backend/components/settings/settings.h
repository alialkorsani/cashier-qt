#ifndef SETTINGS_H
#define SETTINGS_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QQmlEngine>
#include <QJSEngine>
#include <QVariantMap>
class Settings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString dayEndsAt READ dayEndsAt WRITE setDayEndsAt NOTIFY dayEndsAtChanged)
    Q_PROPERTY(int dineInTaxes READ dineInTaxes WRITE setDineInTaxes NOTIFY dineInTaxesChanged)
    Q_PROPERTY(int takeAwayTaxes READ takeAwayTaxes WRITE setTakeAwayTaxes NOTIFY takeAwayTaxesChanged)
    Q_PROPERTY(int deliveryTaxes READ deliveryTaxes WRITE setDeliveryTaxes NOTIFY deliveryTaxesChanged)
    Q_PROPERTY(QString activeCoupon READ activeCoupon WRITE setActiveCoupon NOTIFY activeCouponChanged)
public:
    explicit Settings(QObject *parent = nullptr);
    ~Settings(){}

    static Settings *getInstance();
   static Settings *settings_provider(QQmlEngine *engine, QJSEngine *scriptEngine);

     QString &dayEndsAt() ;
    void setDayEndsAt( QString &newDayEndsAt);

    int dineInTaxes() const;
    void setDineInTaxes(int newDineInTaxes);

    int takeAwayTaxes() const;
    void setTakeAwayTaxes(int newTakeAwayTaxes);

    int deliveryTaxes() const;
    void setDeliveryTaxes(int newDeliveryTaxes);

    QString activeCoupon() const;
    void setActiveCoupon(const QString &newActiveCoupon);

signals:

    void dayEndsAtChanged();

    void dineInTaxesChanged();

    void takeAwayTaxesChanged();

    void deliveryTaxesChanged();

    void activeCouponChanged();

public slots:
    void saveSettings(QVariantMap newSettings);

private:
    static Settings *instance;

    QString m_dayEndsAt;
    int m_dineInTaxes;
    int m_takeAwayTaxes;
    int m_deliveryTaxes;
    void updateSettingValue(QString id, QString value);
    QString m_activeCoupon;
};

#endif // SETTINGS_H
