#include "category.h"

Category::Category(const QString &id, const QString &name, const QString &itemColor, const QString &image, QObject *parent)
    : m_id(id), m_name(name),m_itemColor(itemColor),m_image(image), QObject{parent}
{

}



const QString &Category::name() const
{
    return m_name;
}

void Category::setName(const QString &newName)
{
    if (m_name == newName)
        return;
    m_name = newName;
    emit nameChanged();
}

const QString &Category::id() const
{
    return m_id;
}

void Category::setId(const QString &newId)
{
    if (m_id == newId)
        return;
    m_id = newId;
    emit idChanged();
}

const QString &Category::itemColor() const
{
    return m_itemColor;
}

void Category::setItemColor(const QString &newItemColor)
{
    if (m_itemColor == newItemColor)
        return;
    m_itemColor = newItemColor;
    emit itemColorChanged();
}

const QString &Category::image() const
{
    return m_image;
}

void Category::setImage(const QString &newImage)
{
    if (m_image == newImage)
        return;
    m_image = newImage;
    emit imageChanged();
}
