#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <QObject>

struct Account{
  int id=-1;
  QString name;
  QString role;
  QString username;
  QString password;

};

#endif // ACCOUNT_H
