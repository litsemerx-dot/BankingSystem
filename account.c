#include "account.h"
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

BankAccount *create_account(int id, Client *owner, int64_t balance) {

    if (id <= 0 || owner == NULL || balance < 0)
        return NULL;

    BankAccount *self = malloc(sizeof(BankAccount));

    if (self == NULL)
        return NULL;

    self->id = id;
    self->balance = balance;
    self->owner = owner;

    self->print_info = account_print_info;
    self->deposit = account_deposit;
    self->withdraw = account_withdraw;
    self->destroy = account_destroy;

    return self;

}

void account_destroy(BankAccount *self) {
    if (self == NULL)
        return;

    free(self);
}

void account_print_info(const BankAccount *self) {
    if (self == NULL)
        return;

    printf("Account ID: %d, Balance: %" PRId64 ".%02" PRId64 " RUB\n",
           self->id, self->balance / 100, self->balance % 100);

    if (self->owner != NULL) {
        printf("Owner: ");
        self->owner->print_info(self->owner);
    }
}

int account_deposit(BankAccount *self, int64_t amount) {
    if (self == NULL || amount <= 0)
        return 1;

    if (amount > INT64_MAX - self->balance)
        return 1;

    self->balance += amount;
    return 0;
}

int account_withdraw(BankAccount *self, int64_t amount) {
    if (self == NULL || amount <= 0)
        return 1;

    if (amount > self->balance)
        return 1;

    self->balance -= amount;
    return 0;
}
