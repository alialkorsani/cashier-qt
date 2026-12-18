#include "passwordhash.h"

#include <QByteArray>
#include <QCryptographicHash>
#include <QPasswordDigestor>
#include <QRandomGenerator>
#include <QStringList>

namespace {
const QString kScheme = QStringLiteral("pbkdf2_sha512");
constexpr int kIterations = 210000;
constexpr int kSaltWords = 4; // 16 bytes
constexpr int kKeyBytes = 32;

QByteArray deriveKey(const QString &password, const QByteArray &salt, int iterations)
{
    return QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha512, password.toUtf8(), salt, iterations, kKeyBytes);
}

// Takes the same time wherever the first difference is.
bool sameBytes(const QByteArray &a, const QByteArray &b)
{
    if (a.size() != b.size())
        return false;

    int difference = 0;
    for (qsizetype i = 0; i < a.size(); ++i)
        difference |= a.at(i) ^ b.at(i);
    return difference == 0;
}
}

QString PasswordHash::create(const QString &password)
{
    quint32 words[kSaltWords];
    QRandomGenerator::system()->fillRange(words);
    const QByteArray salt(reinterpret_cast<const char *>(words), sizeof(words));
    const QByteArray key = deriveKey(password, salt, kIterations);

    return QStringList{kScheme,
                       QString::number(kIterations),
                       QString::fromLatin1(salt.toHex()),
                       QString::fromLatin1(key.toHex())}
        .join(QLatin1Char('$'));
}

bool PasswordHash::verify(const QString &password, const QString &stored)
{
    const QStringList parts = stored.split(QLatin1Char('$'));
    if (parts.size() != 4 || parts.at(0) != kScheme)
        return false;

    const int iterations = parts.at(1).toInt();
    const QByteArray salt = QByteArray::fromHex(parts.at(2).toLatin1());
    const QByteArray key = QByteArray::fromHex(parts.at(3).toLatin1());
    if (iterations <= 0 || salt.isEmpty() || key.size() != kKeyBytes)
        return false;

    return sameBytes(deriveKey(password, salt, iterations), key);
}
