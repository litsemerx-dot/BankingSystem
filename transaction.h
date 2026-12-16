#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "account.h"
#include <stdint.h>

typedef struct Transaction {

int id;
BankAccount *sender;
BankAccount *receiver;
int64_t amount;

int (*execute)(struct Transaction *self);
void (*print_info)(const struct Transaction *self);
void (*destroy)(struct Transaction *self);

} Transaction;

Transaction * create_transaction(int id, BankAccount *sender, BankAccount *receiver, int64_t amount);
int transaction_execute(Transaction *self);
void transaction_print_info(const Transaction *self);
void transaction_destroy(Transaction *self);

#endif

