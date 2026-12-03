#include "app.h"

static Stock stock_list[] = {
    {"AAPL", "Apple Inc.", 225.50},
    {"MSFT", "Microsoft Corp.", 415.20},
    {"GOOGL", "Alphabet Inc.", 185.75},
    {"AMZN", "Amazon.com Inc.", 215.30},
    {"NVDA", "NVIDIA Corp.", 142.80},
    {"TSLA", "Tesla Inc.", 330.10}
};

void show_stocks(void) {
    size_t i;
    printf("\n--------------- STOCK MARKET ---------------\n");
    printf("%-10s %-25s %12s\n", "SYMBOL", "COMPANY", "PRICE");
    for (i = 0; i < sizeof(stock_list) / sizeof(stock_list[0]); i++)
        printf("%-10s %-25s $%11.2f\n", stock_list[i].symbol,
               stock_list[i].company, stock_list[i].price);
    printf("--------------------------------------------\n");
}

Stock *find_stock(const char *symbol) {
    size_t i;
    for (i = 0; i < sizeof(stock_list) / sizeof(stock_list[0]); i++)
        if (strcmp(stock_list[i].symbol, symbol) == 0) return &stock_list[i];
    return NULL;
}
