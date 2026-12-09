#include "account.h"
#include <stdlib.h>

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

