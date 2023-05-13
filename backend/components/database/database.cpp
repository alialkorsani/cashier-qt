#include "database.h"

Database::Database(QObject *parent)
    : QObject{parent}
{
}

void Database::connectToDatabase()
{
    QSqlDatabase db =QSqlDatabase::addDatabase("QSQLITE");
    QString db_url=settings->value("DB_URL").toString();

    if(db_url!=""){
        db.setDatabaseName(db_url);
        if(db.open()){
            qInfo()<<"connected to database";
        }else{
            qInfo()<<"connection faild";
        }
    }


}

void Database::setDatabaseUrl(QString url)
{

    settings->setValue("DB_URL", url);
    QFileInfo fileInfo(url);
    QDir dir = fileInfo.dir();
    QString imagesPath = dir.filePath("images");
    settings->setValue("IMAGES_URL", imagesPath);
    connectToDatabase();
    qApp->exit(1000);

}
