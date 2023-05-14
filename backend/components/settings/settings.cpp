#include "settings.h"

Settings *Settings::instance = nullptr;

Settings::Settings(QObject *parent)
    : QObject{parent}
{


    QSqlQuery query;
    if(query.exec("SELECT * FROM settings")){

        while(query.next()){
            QString id= query.value( 0 ).toString();
            QString value =query.value( 1 ).toString();
            updateSettingValue(id,value);

        }


    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }

}

Settings *Settings::getInstance()
{
    if (instance==nullptr){
        qInfo()<<"new settings";
        instance = new Settings;
    }
    qInfo()<<"old settings";
    return instance;
}

Settings *Settings::settings_provider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(engine)
    Q_UNUSED(scriptEngine)

    return Settings::getInstance();
}




QString &Settings::dayEndsAt()
{
    return m_dayEndsAt;
}

void Settings::setDayEndsAt( QString &newDayEndsAt)
{
    if (m_dayEndsAt == newDayEndsAt)
        return;
    m_dayEndsAt = newDayEndsAt;
    qInfo()<<"newDayEndsAt"<<m_dayEndsAt;
    emit dayEndsAtChanged();
}

int Settings::dineInTaxes() const
{
    return m_dineInTaxes;
}

void Settings::setDineInTaxes(int newDineInTaxes)
{
    if (m_dineInTaxes == newDineInTaxes)
        return;
    m_dineInTaxes = newDineInTaxes;
    emit dineInTaxesChanged();
}

int Settings::takeAwayTaxes() const
{
    return m_takeAwayTaxes;
}

void Settings::setTakeAwayTaxes(int newTakeAwayTaxes)
{
    if (m_takeAwayTaxes == newTakeAwayTaxes)
        return;
    m_takeAwayTaxes = newTakeAwayTaxes;
    emit takeAwayTaxesChanged();
}

int Settings::deliveryTaxes() const
{
    return m_deliveryTaxes;
}

void Settings::setDeliveryTaxes(int newDeliveryTaxes)
{
    if (m_deliveryTaxes == newDeliveryTaxes)
        return;
    m_deliveryTaxes = newDeliveryTaxes;
    emit deliveryTaxesChanged();
}

void Settings::saveSettings(QMap<QString,QVariant> newSettings)
{
    QMapIterator<QString, QVariant> i(newSettings);
    while (i.hasNext()) {
        i.next();
        QString key = i.key();
        QString value = i.value().toString();
        qDebug()<< key;
        qInfo() << value;

        // qDebug() << key<<value;
        QString queryString="UPDATE settings SET "
                            "value='"+value+"' WHERE id='"+key+"'";
        qInfo()<<queryString;
        QSqlQuery query ;

        if(!query.exec(queryString)){
            qDebug()<<"update error" << query.lastError().text();
            return;
        }
        updateSettingValue(key,value);


    }






}

void Settings::updateSettingValue(QString id, QString value)
{
    if(id=="dayEndsAt"){
        m_dayEndsAt=value;
    }else if(id=="dineInTaxes"){
        m_dineInTaxes=value.toInt();
    }else if(id=="takeAwayTaxes"){
        m_takeAwayTaxes=value.toInt();
    }else if(id=="deliveryTaxes"){
        m_deliveryTaxes=value.toInt();
    }else if(id=="activeCoupon"){
        m_activeCoupon=value;
    }
}

QString Settings::activeCoupon() const
{
    return m_activeCoupon;
}

void Settings::setActiveCoupon(const QString &newActiveCoupon)
{
    if (m_activeCoupon == newActiveCoupon){
        emit activeCouponChanged();
       return;
    }


    QSqlQuery query;
    query.prepare("UPDATE settings SET value=:value WHERE id='activeCoupon'");

    query.bindValue(":value",newActiveCoupon);
    if(query.exec()){
        m_activeCoupon = newActiveCoupon;
        emit activeCouponChanged();
    }

}
