#ifndef CLIENT_H

#define CLIENT_H

typedef struct Client {
    int id;
    char *name;

    void (*print_info)(const struct Client *self);
    void (*destroy)(struct Client *self);
} Client;

Client *create_client(int id, const char *name);

void client_destroy(Client *self);

void client_print_info(const Client *self);

#endif

