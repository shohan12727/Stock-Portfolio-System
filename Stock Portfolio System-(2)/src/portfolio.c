#include "app.h"

Holding *holdings = NULL;

typedef struct {
    int investor_id;
    char symbol[SYMBOL_LEN];
    int quantity;
    double average_price;
} HoldingRecord;

Holding *find_holding(int investor_id, const char *symbol) {
    Holding *p;
    for (p = holdings; p; p = p->next)
        if (p->investor_id == investor_id && strcmp(p->symbol, symbol) == 0) return p;
    return NULL;
}

void show_portfolio(const Investor *user) {
    Holding *p;
    double total = 0;
    int found = 0;
    printf("\n---------------- YOUR PORTFOLIO ----------------\n");
    printf("%-10s %10s %14s %14s\n", "SYMBOL", "SHARES", "AVG BUY", "MARKET VALUE");
    for (p = holdings; p; p = p->next) {
        Stock *s;
        double value;
        if (p->investor_id != user->id || p->quantity <= 0) continue;
        s = find_stock(p->symbol);
        if (!s) continue;
        value = p->quantity * s->price;
        printf("%-10s %10d $%13.2f $%13.2f\n", p->symbol, p->quantity,
               p->average_price, value);
        total += value;
        found = 1;
    }
    if (!found) printf("No shares owned yet.\n");
    printf("Total market value: $%.2f\n", total);
    printf("------------------------------------------------\n");
}

void buy_stock(Investor *user) {
    char symbol[SYMBOL_LEN];
    int quantity;
    Stock *s;
    Holding *h;
    double total;

    show_stocks();
    read_string("Enter stock symbol: ", symbol, sizeof(symbol));
    for (size_t i = 0; symbol[i]; i++) symbol[i] = (char)toupper((unsigned char)symbol[i]);
    s = find_stock(symbol);
    if (!s) { printf("Unknown stock symbol.\n"); return; }
    quantity = read_int("Number of shares: ");
    if (quantity <= 0) { printf("Quantity must be positive.\n"); return; }
    total = quantity * s->price;
    if (total > user->cash) { printf("Insufficient virtual cash.\n"); return; }

    h = find_holding(user->id, symbol);
    if (!h) {
        h = (Holding *)malloc(sizeof(Holding));
        if (!h) { printf("Memory allocation failed.\n"); return; }
        h->investor_id = user->id; strcpy(h->symbol, symbol);
        h->quantity = 0; h->average_price = 0;
        h->next = holdings; holdings = h;
    }
    h->average_price = ((h->average_price * h->quantity) + total) / (h->quantity + quantity);
    h->quantity += quantity;
    user->cash -= total;
    add_transaction(user->id, "BUY", symbol, quantity, s->price);
    save_all_data();
    printf("Bought %d shares of %s for $%.2f.\n", quantity, symbol, total);
}

void sell_stock(Investor *user) {
    char symbol[SYMBOL_LEN];
    int quantity;
    Stock *s;
    Holding *h;
    double total, realized;

    read_string("Enter stock symbol to sell: ", symbol, sizeof(symbol));
    for (size_t i = 0; symbol[i]; i++) symbol[i] = (char)toupper((unsigned char)symbol[i]);
    s = find_stock(symbol);
    h = find_holding(user->id, symbol);
    if (!s || !h || h->quantity <= 0) { printf("You do not own that stock.\n"); return; }
    quantity = read_int("Number of shares to sell: ");
    if (quantity <= 0 || quantity > h->quantity) {
        printf("Invalid quantity. You currently own %d shares.\n", h->quantity);
        return;
    }
    total = quantity * s->price;
    realized = (s->price - h->average_price) * quantity;
    h->quantity -= quantity;
    user->cash += total;
    add_transaction(user->id, "SELL", symbol, quantity, s->price);
    save_all_data();
    printf("Sold %d shares of %s for $%.2f. Realized P/L: $%.2f\n",
           quantity, symbol, total, realized);
}

void load_holdings(void) {
    FILE *fp = fopen(HOLDING_FILE, "rb");
    HoldingRecord r;
    if (!fp) return;
    while (fread(&r, sizeof(r), 1, fp) == 1) {
        Holding *n = (Holding *)malloc(sizeof(Holding));
        if (!n) break;
        n->investor_id = r.investor_id; strcpy(n->symbol, r.symbol);
        n->quantity = r.quantity; n->average_price = r.average_price;
        n->next = holdings; holdings = n;
    }
    fclose(fp);
}

void save_holdings(void) {
    FILE *fp = fopen(HOLDING_FILE, "wb");
    Holding *p;
    if (!fp) { printf("Warning: could not save holdings.\n"); return; }
    for (p = holdings; p; p = p->next) {
        HoldingRecord r;
        r.investor_id = p->investor_id; strcpy(r.symbol, p->symbol);
        r.quantity = p->quantity; r.average_price = p->average_price;
        fwrite(&r, sizeof(r), 1, fp);
    }
    fclose(fp);
}
