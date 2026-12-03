#include "app.h"

void show_profit_loss(const Investor *user) {
    Holding *p;
    double unrealized = 0, market_value = 0, cost_basis = 0;
    Transaction *t;
    double realized = 0;

    for (p = holdings; p; p = p->next) {
        Stock *s;
        if (p->investor_id != user->id || p->quantity <= 0) continue;
        s = find_stock(p->symbol);
        if (!s) continue;
        market_value += p->quantity * s->price;
        cost_basis += p->quantity * p->average_price;
    }
    unrealized = market_value - cost_basis;

    /* Realized P/L is reconstructed from completed SELL transactions.
       This simplified version uses the current average holding cost where available. */
    for (t = transactions; t; t = t->next) {
        if (t->investor_id == user->id && strcmp(t->type, "SELL") == 0) {
            Holding *h = find_holding(user->id, t->symbol);
            if (h) realized += (t->price - h->average_price) * t->quantity;
        }
    }

    printf("\n--------------- PROFIT / LOSS ---------------\n");
    printf("Cash balance:        $%10.2f\n", user->cash);
    printf("Current stock value: $%10.2f\n", market_value);
    printf("Unrealized P/L:      $%10.2f\n", unrealized);
    printf("Estimated realized P/L: $%8.2f\n", realized);
    printf("---------------------------------------------\n");
}

void generate_report(const Investor *user) {
    char filename[100];
    FILE *fp;
    Holding *p;
    double market_value = 0;
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char date[32] = "unknown-date";

    if (tm_info) strftime(date, sizeof(date), "%Y-%m-%d", tm_info);
    snprintf(filename, sizeof(filename), "data/report_%d_%s.txt", user->id, date);
    fp = fopen(filename, "w");
    if (!fp) { printf("Could not create report file.\n"); return; }

    fprintf(fp, "STOCK PORTFOLIO DAILY REPORT\n");
    fprintf(fp, "Investor: %s (ID: %d)\nDate: %s\n\n", user->name, user->id, date);
    fprintf(fp, "Cash balance: $%.2f\n\n", user->cash);
    fprintf(fp, "%-10s %10s %14s %14s\n", "SYMBOL", "SHARES", "AVG BUY", "MARKET VALUE");
    for (p = holdings; p; p = p->next) {
        Stock *s;
        double value;
        if (p->investor_id != user->id || p->quantity <= 0) continue;
        s = find_stock(p->symbol);
        if (!s) continue;
        value = p->quantity * s->price;
        market_value += value;
        fprintf(fp, "%-10s %10d $%13.2f $%13.2f\n",
                p->symbol, p->quantity, p->average_price, value);
    }
    fprintf(fp, "\nStock market value: $%.2f\n", market_value);
    fprintf(fp, "Total account value: $%.2f\n", user->cash + market_value);
    fclose(fp);
    printf("Report generated: %s\n", filename);
}
