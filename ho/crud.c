#include "header_server.h"

void add(int id, double importo, const char *causale){
    Movimento *m = malloc(sizeof(Movimento));
    m->id = id;
    m->importo = importo;
    strncpy(m->causale, causale, sizeof(m->causale));
    m->next = head;
    head = m;
}

void list(int client_socket){
    pthread_mutex_lock(&lock);
    Movimento *current = head;
    char buffer[BUFFER_SIZE];
    while (current) {
        snprintf(buffer, sizeof(buffer), "ID: %d, Importo: %.2f, Causale: %s\n", current->id, current->importo, current->causale);
        send(client_socket, buffer, strlen(buffer), 0);
        current = current->next;
    }
    pthread_mutex_unlock(&lock);
}

int delete(int id){
    Movimento *current = head, *prev = NULL;
    while (current){
        if (current->id == id){
            if (prev) prev->next = current->next;
            else head = current->next;
            free(current);
            return 1;
        }
        prev = current;
        current = current->next;
    }
    return 0;
}

int update(int id, double importo, const char *causale){
    Movimento *current = head;
    while (current){
        if (current->id == id){
            current->importo = importo;
            strncpy(current->causale, causale, sizeof(current->causale));
            return 1;
        }
        current = current->next;
    }
    return 0;
}