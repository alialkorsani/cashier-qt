#ifndef SCHEMA_H
#define SCHEMA_H

#include <QStringList>

// Run on every start: creates what is missing and leaves existing data alone.
// The lists read columns by position, so keep the column order.
namespace Schema {
inline const QStringList statements = {
    R"(CREATE TABLE IF NOT EXISTS users (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        name TEXT NOT NULL,
        username TEXT NOT NULL UNIQUE,
        password TEXT NOT NULL,
        role TEXT NOT NULL))",
    R"(CREATE TABLE IF NOT EXISTS categories (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        name TEXT,
        image TEXT))",
    R"(CREATE TABLE IF NOT EXISTS items (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        category INTEGER REFERENCES categories(id),
        name TEXT,
        price NUMERIC,
        image TEXT))",
    R"(CREATE TABLE IF NOT EXISTS orders (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        totalPrice INTEGER,
        date TEXT,
        orderNumber INTEGER,
        discount REAL,
        orderType TEXT,
        taxes NUMERIC,
        status TEXT,
        coupon TEXT,
        subtotalPrice INTEGER))",
    R"(CREATE TABLE IF NOT EXISTS order_items (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        name TEXT,
        itemId INTEGER REFERENCES items(id),
        categoryId INTEGER REFERENCES categories(id),
        count INTEGER,
        notes TEXT,
        price NUMERIC,
        orderId INTEGER,
        discount NUMERIC))",
    R"(CREATE TABLE IF NOT EXISTS coupons (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        code TEXT,
        off INTEGER,
        fromDate TEXT,
        toDate TEXT,
        enabled TEXT,
        title TEXT))",
    R"(CREATE TABLE IF NOT EXISTS settings (
        id TEXT PRIMARY KEY,
        value TEXT))",
    R"(INSERT OR IGNORE INTO settings (id, value) VALUES
        ('dayEndsAt', '03:00'),
        ('dineInTaxes', '0'),
        ('takeAwayTaxes', '0'),
        ('deliveryTaxes', '0'),
        ('activeCoupon', ''))",
    // Older databases stored months without a leading zero ("2023-9-30"),
    // which does not sort correctly as text.
    R"(UPDATE orders SET date = substr(date, 1, 5) || '0' || substr(date, 6)
        WHERE date LIKE '____-_-%')",
};
}

#endif // SCHEMA_H
