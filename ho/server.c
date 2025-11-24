#include "header_server.h"

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
Movimento *head = NULL;

void *client_handler(void *arg){
    int client_socket = *(int *)arg;
    free(arg);
    char buffer[BUFFER_SIZE];

    while (1){
        memset(buffer, 0, sizeof(buffer));
        int val = recv(client_socket, buffer, sizeof(buffer), 0);
        if (val <= 0) break;

        char cmd[16], causale[100];
        int id;
        double importo;

        if (sscanf(buffer, "ADD %d %lf %99[^\n]", &id, &importo, causale) == 3){
            pthread_mutex_lock(&lock);
            add(id, importo, causale);
            pthread_mutex_unlock(&lock);
            send(client_socket, "Movimento aggiunto.\n", 20, 0);
        } else if (sscanf(buffer, "DELETE %d", &id) == 1){
            pthread_mutex_lock(&lock);
            int ris = delete(id);
            pthread_mutex_unlock(&lock);
            if (ris) send(client_socket, "Movimento rimosso.\n", 19, 0);
            else send(client_socket, "Movimento non trovato.\n", 23, 0);
        } else if (sscanf(buffer, "UPDATE %d %lf %99[^\n]", &id, &importo, causale) == 3){
            pthread_mutex_lock(&lock);
            int ris = update(id, importo, causale);
            pthread_mutex_unlock(&lock);
            if (ris) send(client_socket, "Movimento aggiornato.\n", 22, 0);
            else send(client_socket, "Movimento non trovato.\n", 23, 0);
        } else if (strncmp(buffer, "LIST", 4) == 0){
            list(client_socket);
        } else {
            send(client_socket, "Comando non valido.\n", 20, 0);
        }
    }
    close(client_socket);
    return NULL;
}

int main(){
    int server_fd, *client_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, MAX_NUM);

    printf("Server in ascolto sulla porta %d...\n", PORT);

    while (1){
        client_socket = malloc(sizeof(int));
        *client_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        pthread_t tid;
        pthread_create(&tid, NULL, client_handler, client_socket);
        pthread_detach(tid);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}