#include "database.h"
#include "schema.h"

Database::Database(QObject *parent)
    : QObject{parent}
{
}

void Database::connectToDatabase()
{
    if (settings->value("DB_URL").toString().isEmpty())
        useDefaultLocation();

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(settings->value("DB_URL").toString());

    if (!db.open()) {
        qWarning() << "connection failed" << db.lastError().text();
        return;
    }
    createSchema(db);
}

void Database::setDatabaseUrl(QString url)
{
    saveLocation(url);
    // main() starts the app again when it exits with this code.
    QCoreApplication::exit(1000);
}

void Database::useDefaultLocation()
{
    const QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    saveLocation(dir.filePath("cashier.db"));
}

void Database::saveLocation(const QString &path)
{
    const QString imagesPath = QFileInfo(path).dir().filePath("images");
    if (!QDir().mkpath(imagesPath))
        qWarning() << "could not create" << imagesPath;

    settings->setValue("DB_URL", path);
    settings->setValue("IMAGES_URL", imagesPath);
}

void Database::createSchema(QSqlDatabase &db)
{
    for (const QString &statement : Schema::statements) {
        QSqlQuery query(db);
        if (!query.exec(statement))
            qWarning() << "schema error" << query.lastError().text();
    }
}
