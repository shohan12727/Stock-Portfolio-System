#ifndef APP_H  //header guards.
#define APP_H  //header guards.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>



#define NAME_LEN 50
#define EMAIL_LEN 100
#define PASSWORD_LEN 50
#define SYMBOL_LEN 16
#define STARTING_CASH 10000.0

#define INVESTOR_FILE "data/investors.dat"
#define HOLDING_FILE "data/holdings.dat"
#define TRANSACTION_FILE "data/transactions.dat"

typedef struct Investor {
    int id;
    char name[NAME_LEN];
    char email[EMAIL_LEN];
    char password[PASSWORD_LEN];
    double cash;
    struct Investor *next;
} Investor;

typedef struct Holding {
    int investor_id;
    char symbol[SYMBOL_LEN];
    int quantity;
    double average_price;
    struct Holding *next;
} Holding;

typedef struct Transaction {
    int id;
    int investor_id;
    char type[8];
    char symbol[SYMBOL_LEN];
    int quantity;
    double price;
    double total;
    char timestamp[32];
    struct Transaction *next;
} Transaction;

typedef struct {
    char symbol[SYMBOL_LEN];
    char company[50];
    double price;
} Stock;

extern Investor *investors;
extern Holding *holdings;
extern Transaction *transactions;

void register_investor(void);
Investor *login_investor(void);
void show_investor_balance(const Investor *user);

void show_stocks(void);
Stock *find_stock(const char *symbol);

Holding *find_holding(int investor_id, const char *symbol);
void show_portfolio(const Investor *user);
void buy_stock(Investor *user);
void sell_stock(Investor *user);

void add_transaction(int investor_id, const char *type, const char *symbol,
                     int quantity, double price);
void show_transactions(const Investor *user);

void show_profit_loss(const Investor *user);
void generate_report(const Investor *user);

void load_all_data(void);
void save_all_data(void);
void free_all_data(void);
void load_investors(void);
void save_investors(void);
void load_holdings(void);
void save_holdings(void);
void load_transactions(void);
void save_transactions(void);

int read_int(const char *prompt);
double read_double(const char *prompt);
void read_string(const char *prompt, char *out, size_t size);
void pause_enter(void);

#endif  //header guards.