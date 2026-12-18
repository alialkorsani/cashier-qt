# Juice store cashier

A desktop point-of-sale app built for a juice store as a freelance project in 2022 and 2023, with C++, Qt 6 and QML.

This is a clean copy of the original: the shop's name, logo, address and data have been removed.

## Features

- Dine-in, takeaway and delivery orders, each with its own tax rate
- Categories and items with photos and prices
- Discount coupons with start and end dates
- Order history filtered by date and order type, with income and tax totals
- A configurable end of day, so orders after midnight count towards the right day
- Arabic receipts printed on two network thermal printers (ESC/POS over TCP)
- Login, with settings only for the admin

## Built with

C++ · Qt 6 (Quick, Sql, Network, PrintSupport) · QML · SQLite · CMake

## Build

You need Qt 6.5 or newer, CMake 3.16 or newer, and a C++17 compiler.

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/<platform>
cmake --build build
```

## First run

The app creates an empty SQLite database in your user data folder and asks you to create the admin account. You can choose another database file in Settings.

Before using it in a shop, set the receipt text and printer addresses in `backend/components/printer/receiptconfig.h`, and replace `images/logo.png`, `images/logo-print.png` and `images/qr-code.png`.

## Project layout

| Folder | What it holds |
|---|---|
| `backend/components` | C++ lists and models for orders, items, coupons, accounts, settings and printing |
| `screens` | One folder for each screen |
| `components` | Shared QML controls |
| `theme`, `icons`, `images` | Colours, icons and pictures |
