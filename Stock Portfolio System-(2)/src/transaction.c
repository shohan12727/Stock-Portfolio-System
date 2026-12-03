#include "app.h"

Transaction *transactions = NULL;

typedef struct {
    int id, investor_id;
    char type[8], symbol[SYMBOL_LEN];
    int quantity;
    double price, total;
    char timestamp[32];
} TransactionRecord;

int next_transaction_id(void) {
    int max_id = 0;
    Transaction *p;
    for (p = transactions; p; p = p->next) if (p->id > max_id) max_id = p->id;
    return max_id + 1;
}

void add_transaction(int investor_id, const char *type, const char *symbol,
                     int quantity, double price) {
    Transaction *n = (Transaction *)malloc(sizeof(Transaction));
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    if (!n) { printf("Warning: transaction could not be recorded.\n"); return; }
    memset(n, 0, sizeof(*n));
    n->id = next_transaction_id(); n->investor_id = investor_id;
    strcpy(n->type, type); strcpy(n->symbol, symbol);
    n->quantity = quantity; n->price = price; n->total = quantity * price;
    if (tm_info) strftime(n->timestamp, sizeof(n->timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    n->next = transactions; transactions = n;
}

void show_transactions(const Investor *user) {
    Transaction *p;
    int found = 0;
    printf("\n---------------- TRANSACTION HISTORY ----------------\n");
    printf("%-5s %-6s %-8s %8s %12s %12s  %s\n",
           "ID", "TYPE", "SYMBOL", "SHARES", "PRICE", "TOTAL", "DATE");
    for (p = transactions; p; p = p->next) {
        if (p->investor_id != user->id) continue;
        printf("%-5d %-6s %-8s %8d $%11.2f $%11.2f  %s\n",
               p->id, p->type, p->symbol, p->quantity, p->price, p->total, p->timestamp);
        found = 1;
    }
    if (!found) printf("No transactions found.\n");
    printf("------------------------------------------------------\n");
}

void load_transactions(void) {
    FILE *fp = fopen(TRANSACTION_FILE, "rb");
    TransactionRecord r;
    if (!fp) return;
    while (fread(&r, sizeof(r), 1, fp) == 1) {
        Transaction *n = (Transaction *)malloc(sizeof(Transaction));
        if (!n) break;
        n->id = r.id; n->investor_id = r.investor_id;
        strcpy(n->type, r.type); strcpy(n->symbol, r.symbol);
        n->quantity = r.quantity; n->price = r.price; n->total = r.total;
        strcpy(n->timestamp, r.timestamp);
        n->next = transactions; transactions = n;
    }
    fclose(fp);
}

void save_transactions(void) {
    FILE *fp = fopen(TRANSACTION_FILE, "wb");
    Transaction *p;
    if (!fp) { printf("Warning: could not save transactions.\n"); return; }
    for (p = transactions; p; p = p->next) {
        TransactionRecord r;
        r.id = p->id; r.investor_id = p->investor_id;
        strcpy(r.type, p->type); strcpy(r.symbol, p->symbol);
        r.quantity = p->quantity; r.price = p->price; r.total = p->total;
        strcpy(r.timestamp, p->timestamp);
        fwrite(&r, sizeof(r), 1, fp);
    }
    fclose(fp);
}
