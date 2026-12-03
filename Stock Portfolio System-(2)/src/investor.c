#include "app.h"

Investor *investors = NULL;

typedef struct {
    int id;
    char name[NAME_LEN], email[EMAIL_LEN], password[PASSWORD_LEN];
    double cash;
} InvestorRecord;

int next_investor_id(void) {
    int max_id = 0;
    Investor *p;
    for (p = investors; p; p = p->next) if (p->id > max_id) max_id = p->id;
    return max_id + 1;
}

void register_investor(void) {
    Investor *p, *node;
    char name[NAME_LEN], email[EMAIL_LEN], password[PASSWORD_LEN];

    read_string("Full name: ", name, sizeof(name));
    read_string("Email: ", email, sizeof(email));
    read_string("Password (demo only): ", password, sizeof(password));

    if (!name[0] || !email[0] || !password[0]) {
        printf("All fields are required.\n");
        return;
    }
    for (p = investors; p; p = p->next) {
        if (strcmp(p->email, email) == 0) {
            printf("An account with that email already exists.\n");
            return;
        }
    }

    node = (Investor *)malloc(sizeof(Investor));
    if (!node) {
        printf("Memory allocation failed.\n");
        return;
    }
    memset(node, 0, sizeof(*node));
    node->id = next_investor_id();
    strcpy(node->name, name);
    strcpy(node->email, email);
    strcpy(node->password, password);
    node->cash = STARTING_CASH;
    node->next = investors;
    investors = node;
    save_all_data();
    printf("Registration successful. Investor ID: %d\n", node->id);
    printf("Starting virtual cash: $%.2f\n", node->cash);
}

Investor *login_investor(void) {
    char email[EMAIL_LEN], password[PASSWORD_LEN];
    Investor *p;
    read_string("Email: ", email, sizeof(email));
    read_string("Password: ", password, sizeof(password));

    for (p = investors; p; p = p->next) {
        if (strcmp(p->email, email) == 0 && strcmp(p->password, password) == 0) {
            printf("Welcome, %s!\n", p->name);
            return p;
        }
    }
    printf("Invalid email or password.\n");
    return NULL;
}

void show_investor_balance(const Investor *user) {
    printf("Virtual cash balance: $%.2f\n", user->cash);
}

void load_investors(void) {
    FILE *fp = fopen(INVESTOR_FILE, "rb");
    InvestorRecord r;
    if (!fp) return;
    while (fread(&r, sizeof(r), 1, fp) == 1) {
        Investor *n = (Investor *)malloc(sizeof(Investor));
        if (!n) break;
        n->id = r.id; strcpy(n->name, r.name); strcpy(n->email, r.email);
        strcpy(n->password, r.password); n->cash = r.cash;
        n->next = investors; investors = n;
    }
    fclose(fp);
}

void save_investors(void) {
    FILE *fp = fopen(INVESTOR_FILE, "wb");
    Investor *p;
    if (!fp) { printf("Warning: could not save investors.\n"); return; }
    for (p = investors; p; p = p->next) {
        InvestorRecord r;
        r.id = p->id; strcpy(r.name, p->name); strcpy(r.email, p->email);
        strcpy(r.password, p->password); r.cash = p->cash;
        fwrite(&r, sizeof(r), 1, fp);
    }
    fclose(fp);
}
