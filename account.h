#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "client.h"
#include <stdint.h>

typedef struct BankAccount{

    int id;
    int64_t balance;
    Client * owner;

    void (*print_info)(const struct BankAccount *self);
    int (*deposit)(struct BankAccount *self, int64_t amount);
    int (*withdraw)(struct BankAccount *self, int64_t amount);
    void (*destroy)(struct BankAccount *self);

}BankAccount;

BankAccount *create_account(int id, Client *owner, int64_t balance);
void account_print_info(const BankAccount *self);
int account_deposit(BankAccount *self, int64_t amount);
int account_withdraw(BankAccount *self, int64_t amount);
void account_destroy(BankAccount *self);

#endif


