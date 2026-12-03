#include "app.h"

/* Storage helpers are implemented in the corresponding feature modules. */
void load_investors(void);
void save_investors(void);
void load_holdings(void);
void save_holdings(void);
void load_transactions(void);
void save_transactions(void);

void load_all_data(void) {
#ifdef _WIN32
    system("if not exist data mkdir data");
#else
    system("mkdir -p data");
#endif
    load_investors();
    load_holdings();
    load_transactions();
}

void save_all_data(void) {
    save_investors();
    save_holdings();
    save_transactions();
}

void free_all_data(void) {
    Investor *i;
    Holding *h;
    Transaction *t;
    while (investors) { i = investors; investors = investors->next; free(i); }
    while (holdings) { h = holdings; holdings = holdings->next; free(h); }
    while (transactions) { t = transactions; transactions = transactions->next; free(t); }
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int read_int(const char *prompt) {
    char line[128], *end;
    long value;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) return 0;
        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != line && (*end == '\n' || *end == '\0')) return (int)value;
        printf("Please enter a valid whole number.\n");
    }
}

double read_double(const char *prompt) {
    char line[128], *end;
    double value;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) return 0;
        value = strtod(line, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end != line && (*end == '\n' || *end == '\0')) return value;
        printf("Please enter a valid number.\n");
    }
}

void read_string(const char *prompt, char *out, size_t size) {
    size_t len;
    printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) { out[0] = '\0'; return; }
    len = strlen(out);
    if (len && out[len - 1] == '\n') out[len - 1] = '\0';
    else clear_input_buffer();
}

void pause_enter(void) {
    char line[8];
    printf("\nPress Enter to continue...");
    (void)fgets(line, sizeof(line), stdin);
}
