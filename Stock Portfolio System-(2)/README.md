# Stock Portfolio Management System

A terminal-based stock trading simulator written in standard C. It uses linked lists in memory and binary files for persistence.

## Features
- Investor registration and login
- Virtual cash balance
- Predefined simulated stocks
- Buy and sell shares
- Portfolio and transaction history
- Realized and unrealized profit/loss
- Text-based daily portfolio report

## Requirements
- GCC or another C99-compatible compiler
- Windows, Linux, or macOS terminal



## Notes
- This is an educational simulator. It does not connect to a real stock exchange.
- Each new investor starts with $10,000.00 in virtual cash.
- Stock prices are predefined simulated values. They can be changed in `src/stock.c`.
- The application uses a simple demo login system. Passwords are stored as plain text in local files; do not use real passwords.
- Monetary values are stored as `double` for simplicity in this learning project. Production financial systems should use integer minor units or a decimal type.
