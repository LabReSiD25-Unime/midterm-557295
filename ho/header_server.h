#ifndef HEADER_SERVER_H
#define HEADER_SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_NUM 10

typedef struct movimento {
    int id;
    double importo;
    char causale[100];
    struct movimento *next;
} Movimento;

extern Movimento *head;
extern pthread_mutex_t lock;

void add(int id, double importo, const char *causale);
int delete(int id);
int update(int id, double importo, const char *causale);
void list(int client_socket);


#endif