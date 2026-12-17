#include "client.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Client *create_client(int id, const char*name) {
    if (id <= 0 || name == NULL || name[0] == '\0')
        return NULL;

    Client *self = malloc(sizeof(Client) * 1);
    if (self == NULL)
        return NULL;

    self->id = id;
    
    self->name = malloc(sizeof(char) * (strlen(name) + 1));
    if (self->name == NULL){
        free(self); 
        return NULL;
    }

    strcpy(self->name, name);
    self->print_info = client_print_info;
    self->destroy = client_destroy;

    return self;
}

void client_destroy(Client *self){
    if (self == NULL)
        return;

    free(self->name);
    free(self);
}


    
void client_print_info(const Client *self) {
    if (self == NULL)
        return;

    printf("Client ID: %d, Name: %s\n", self->id, self->name);
}
