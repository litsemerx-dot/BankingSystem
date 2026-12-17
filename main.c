#include "client.h"
#include "account.h"
#include "transaction.h"
#include <stdio.h>
#include <stdint.h>

int main(void) {
    Client *client_a = NULL;
    Client *client_b = NULL;
    BankAccount *account_a = NULL;
    BankAccount *account_b = NULL;
    Transaction *transfer = NULL;
    Transaction *failed_transfer = NULL;
    int result = 1;

    client_a = create_client(1, "Alex");
    if (client_a == NULL)
        goto cleanup;

    client_b = create_client(2, "Max");
    if (client_b == NULL)
        goto cleanup;

    account_a = create_account(101, client_a, 10000);
    if (account_a == NULL)
        goto cleanup;

    account_b = create_account(102, client_b, 2000);
    if (account_b == NULL)
        goto cleanup;

    printf("Initial state:\n");
    account_a->print_info(account_a);
    account_b->print_info(account_b);

    printf("\nDeposit 50.00 RUB into account A:\n");
    if (account_a->deposit(account_a, 5000) != 0)
        goto cleanup;
    account_a->print_info(account_a);

    printf("\nWithdraw 20.00 RUB from account A:\n");
    if (account_a->withdraw(account_a, 2000) != 0)
        goto cleanup;
    account_a->print_info(account_a);

    printf("\nTransfer 30.00 RUB from A to B:\n");
    transfer = create_transaction(1, account_a, account_b, 3000);
    if (transfer == NULL)
        goto cleanup;
    transfer->print_info(transfer);
    if (transfer->execute(transfer) != 0)
        goto cleanup;
    account_a->print_info(account_a);
    account_b->print_info(account_b);

    printf("\nTry to transfer 200.00 RUB from A to B:\n");
    failed_transfer = create_transaction(2, account_a, account_b, 20000);
    if (failed_transfer == NULL)
        goto cleanup;
    failed_transfer->print_info(failed_transfer);
    if (failed_transfer->execute(failed_transfer) != 1)
        goto cleanup;
    printf("Transfer rejected: insufficient funds.\n");

    printf("\nFinal state:\n");
    account_a->print_info(account_a);
    account_b->print_info(account_b);

    // ЗДЕСЬ ПРОПИСАЛ ПРОСТО МЕНЮ, ОФОРМЛЕНИЕ

    int choice, number, amount, status;
    int transaction_id = 3;

    while(1) {
        printf("\n===== BANKING SYSTEM =====\n");
        printf("1. Show accounts\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transfer\n");
        printf("0. Exit\n");

        printf("Choose operation: ");
        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 0)
            break;

        if (choice == 1) {
            account_a->print_info(account_a);
            account_b->print_info(account_b);
            continue;
        }

        if (choice < 2 || choice > 4)
        continue;

        printf("Choose account (1 or 2): ");
        if (scanf("%d", &number) != 1)
            break;

        if (number != 1 && number != 2)
            continue;

        BankAccount *selected =
            number == 1 ? account_a : account_b;

        printf("Amount in RUB: ");
        if (scanf("%d", &amount) != 1)
            break;

        if (amount <= 0) {
            printf("Invalid amount!\n");
            continue;
        }

        int64_t money = (int64_t)amount * 100;

        if (choice == 2) {
            status = selected->deposit(selected, money);
        }
        else if (choice == 3) {
            status = selected->withdraw(selected, money);
        }
        else {
        BankAccount *receiver =
            selected == account_a ? account_b : account_a;

        Transaction *t = create_transaction(
            transaction_id++, selected, receiver, money
        );

        if (t == NULL)
            continue;

        status = t->execute(t);
        t->destroy(t);
    }

        if (status == 0)
            printf("Operation successful!\n");
        else
            printf("Operation rejected!\n");

        account_a->print_info(account_a);
        account_b->print_info(account_b);
    }


    // ДО СЮДА

    result = 0;

cleanup:
    if (failed_transfer != NULL)
        failed_transfer->destroy(failed_transfer);
    if (transfer != NULL)
        transfer->destroy(transfer);
    if (account_b != NULL)
        account_b->destroy(account_b);
    if (account_a != NULL)
        account_a->destroy(account_a);
    if (client_b != NULL)
        client_b->destroy(client_b);
    if (client_a != NULL)
        client_a->destroy(client_a);

    if (result != 0)
        fprintf(stderr, "Unexpected error.\n");

    return result;
}
