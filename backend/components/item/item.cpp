#include "item.h"

Item::Item(QObject *parent)
    : QObject{parent}
{

}

QVariantList Item::list()
{
QVariantList items;
  return items;
}

void Item::addItem( QVariantMap item)
{
qInfo()<<"add item fired";
}

void Item::setCategory(int category)
{
     m_category=category;
    qInfo()<<"selected category: "<<m_category;

}

void Item::setItems( QVariantList items)
{

}
