#include "app.h"    

static void investor_menu(Investor *user) {
    int choice;
    do {
        printf("\n========== STOCK PORTFOLIO ==========\n");
        printf("Logged in as: %s | Cash: $%.2f\n", user->name, user->cash);
        printf("1. View stock market\n");
        printf("2. Buy stocks\n");
        printf("3. Sell stocks\n");
        printf("4. View portfolio\n");
        printf("5. View transaction history\n");
        printf("6. View profit / loss\n");
        printf("7. Generate portfolio report\n");
        printf("8. Deposit virtual cash\n");
        printf("9. Logout\n");
        printf("====================================\n");
        choice = read_int("Choose an option: ");

        switch (choice) {
            case 1: show_stocks(); break;
            case 2: buy_stock(user); break;
            case 3: sell_stock(user); break;
            case 4: show_portfolio(user); break;
            case 5: show_transactions(user); break;
            case 6: show_profit_loss(user); break;
            case 7: generate_report(user); break;
            case 8: {
                double amount = read_double("Deposit amount: $");
                if (amount > 0) {
                    user->cash += amount;
                    save_all_data();
                    printf("Deposit successful. New balance: $%.2f\n", user->cash);
                } else {
                    printf("Amount must be greater than zero.\n");
                }
                break;
            }
            case 9: printf("Logged out.\n"); break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 9) pause_enter();
    } while (choice != 9);
}

int main(void) {
    int choice;
    Investor *user;

    load_all_data();
    printf("=====================================\n");
    printf("       STOCK PORTFOLIO MANAGER\n");
    printf("        VIRTUAL TRADING SYSTEM\n");
    printf("=====================================\n");

    do {
        printf("\n1. Register\n2. Login\n3. Exit\n");
        choice = read_int("Choose an option: ");
        switch (choice) {
            case 1:
                register_investor();
                pause_enter();
                break;
            case 2:
                user = login_investor();
                if (user) investor_menu(user);
                else pause_enter();
                break;
            case 3:
                save_all_data();
                printf("Data saved. Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
                pause_enter();
        }
    } while (choice != 3);

    free_all_data();
    return 0;
}
