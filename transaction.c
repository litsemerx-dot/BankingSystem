#include "transaction.h"
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

Transaction *create_transaction(int id, BankAccount *sender, BankAccount *receiver, int64_t amount){
    if (id <= 0 || sender == NULL || receiver == NULL || sender == receiver || amount <= 0)
        return NULL;

    Transaction *self = malloc(sizeof(Transaction));

    if (self == NULL)
        return NULL;


    self->id = id;
    self->sender = sender;
    self->receiver = receiver;
    self->amount = amount;

    self->execute = transaction_execute;
    self->print_info = transaction_print_info;
    self->destroy = transaction_destroy;

    return self;
}

void transaction_destroy(Transaction *self) {
    if (self == NULL)
        return;

    free(self);
}

int transaction_execute(Transaction *self) {
    if (self == NULL || self->sender == NULL || self->receiver == NULL)
        return 1;

    BankAccount *sender = self->sender;
    BankAccount *receiver = self->receiver;
    int64_t amount = self->amount;

    if (sender == receiver || amount <= 0)
        return 1;

    if (amount > sender->balance)
        return 1;

    if (amount > INT64_MAX - receiver->balance)
        return 1;

    int64_t old_sender_balance = sender->balance;
    int64_t old_receiver_balance = receiver->balance;

    if (sender->withdraw(sender, amount) != 0)
        return 1;

    if (receiver->deposit(receiver, amount) != 0) {
        sender->balance = old_sender_balance;
        receiver->balance = old_receiver_balance;
        return 1;
    }

    return 0;
}

void transaction_print_info(const Transaction *self) {
    if (self == NULL)
        return;

    printf("Transaction ID: %d, Amount: %" PRId64 ".%02" PRId64 " RUB\n",
           self->id, self->amount / 100, self->amount % 100);

    if (self->sender != NULL)
        printf("Sender account ID: %d\n", self->sender->id);

    if (self->receiver != NULL)
        printf("Receiver account ID: %d\n", self->receiver->id);
}
