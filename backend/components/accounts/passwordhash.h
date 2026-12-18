#ifndef PASSWORDHASH_H
#define PASSWORDHASH_H

#include <QString>

// Salted PBKDF2 password hashes, stored as "pbkdf2_sha512$iterations$salt$key".
namespace PasswordHash {
QString create(const QString &password);
bool verify(const QString &password, const QString &stored);
}

#endif // PASSWORDHASH_H
