#include "header_client.h"

int main(){
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char buffer[BUFFER_SIZE];
    while (1){
        printf("Inserisci comando: \n ->ADD <id> <importo> <causale>\n ->DELETE <id>\n ->UPDATE <id> <importo> <causale>\n ->LIST\n");
        fgets(buffer, sizeof(buffer), stdin);
        send(sock, buffer, strlen(buffer), 0);

        memset(buffer, 0, sizeof(buffer));
        int val = recv(sock, buffer, sizeof(buffer), 0);
        if (val > 0){
            printf("Risposta dal server:\n%s", buffer);
        }
    }
    close(sock);
    return 0;
}