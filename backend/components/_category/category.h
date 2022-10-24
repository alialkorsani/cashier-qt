#ifndef CATEGORY_H
#define CATEGORY_H

#include <QObject>
#include <QByteArray>

class Category : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString id READ id WRITE setId NOTIFY idChanged)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(QString itemColor READ itemColor WRITE setItemColor NOTIFY itemColorChanged)
    Q_PROPERTY(QString image READ image WRITE setImage NOTIFY imageChanged)

public:
    explicit Category(const QString &id ,const QString &name,const QString &itemColor,const QString &image , QObject *parent = nullptr);


    const QString &name() const;
    void setName(const QString &newName);

    const QString &id() const;
    void setId(const QString &newId);

    const QString &itemColor() const;
    void setItemColor(const QString &newItemColor);

    const QString &image() const;
    void setImage(const QString &newImage);

signals:

    void nameChanged();
    void idChanged();

    void itemColorChanged();

    void imageChanged();

private:
    QString m_name;
    QString m_id;
    QString m_itemColor;
    QString m_image;
};

#endif // CATEGORY_H
