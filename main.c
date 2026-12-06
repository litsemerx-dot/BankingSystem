#include "client.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

// Временная заглушка метода тиммейта
void client_print_info(const Client *self) {
    printf("ID: %d, Name: %s\n", self->id, self->name);
}

int main(void) {
    Client *client = create_client(1, "Andrey");

    assert(client != NULL);
    assert(client->id == 1);
    assert(strcmp(client->name, "Andrey") == 0);

    client->print_info(client);

    assert(create_client(-1, "Andrey") == NULL);
    assert(create_client(1, NULL) == NULL);
    assert(create_client(1, "") == NULL);

    client->destroy(client);
    client = NULL;

    client_destroy(NULL);

    printf("All tests passed!\n");

    return 0;
}