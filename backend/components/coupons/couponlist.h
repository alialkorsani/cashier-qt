#ifndef COUPONLIST_H
#define COUPONLIST_H

#include <QObject>
#include <QVariantMap>
struct CouponItem
{
    int id;
    bool off;
    QString fromDate;
    QString toDate;
    QString code;
    bool enabled;
    QString description;
};


class CouponList : public QObject
{
    Q_OBJECT
public:
    explicit CouponList(QObject *parent = nullptr);
    QVector<CouponItem> items() const ;
    bool setItemAt(int index,CouponItem &item);


signals:
    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();

    void dataChanged(int index);

public slots:
    void appendItem(QVariantMap item);
    void removeItem(int index);


private:

    QVector<CouponItem> mItems;

};

#endif // COUPONLIST_H
