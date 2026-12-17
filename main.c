#include "client.h"
#include "account.h"
#include "transaction.h"
#include <stdio.h>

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
