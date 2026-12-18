#ifndef RECEIPTCONFIG_H
#define RECEIPTCONFIG_H

#include <QString>

// Text and printer addresses for one shop. Change these before building.
// The logo and QR code are images/logo-print.png and images/qr-code.png.
namespace ReceiptConfig {
inline const QString shopAddress = QStringLiteral("عنوان المحل");
inline const QString thankYou = QStringLiteral("شكرا لزيارتكم");
inline const QString followUs = QStringLiteral("زوروا صفحاتنا على مواقع التواصل الاجتماعي");

inline const QString printer1Address = QStringLiteral("192.168.1.100");
inline const QString printer2Address = QStringLiteral("192.168.1.101");
inline constexpr quint16 printerPort = 9100;
}

#endif // RECEIPTCONFIG_H
