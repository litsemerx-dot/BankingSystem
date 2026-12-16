#include "transaction.h"
#include <stdlib.h>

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
