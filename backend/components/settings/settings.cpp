#include "settings.h"

Settings *Settings::instance = nullptr;

Settings::Settings(QObject *parent)
    : QObject{parent}
{

m_dayEndsAt="03:00";
//    QSqlQuery query;
//    if(query.exec("SELECT * FROM settings")){

//        while(query.next()){
//            int id= query.value( 0 ).toInt();
//            QString value =query.value( 1 ).toString();
//            switch (id) {
//            case 1:
//                m_dayEndsAt=value;
//                break;
//            case 2:
//                m_dineInTaxes=value.toInt();
//                  break;
//            case 3:
//                m_takeAwayTaxes=value.toInt();
//                  break;
//            case 4:
//                m_deliveryTaxes=value.toInt();
//                  break;
//            default:
//                break;
//            }


//        }


//    }else {
//        qInfo()<<"query error"<<query.lastError().text();
//    }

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
