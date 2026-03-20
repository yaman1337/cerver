#ifndef CERVER_SERVER_H
#define CERVER_SERVER_H

#include "platform.h"

#define MAX_BUFFER 4096
#define MAX_CONNECTIONS 10

typedef struct {
    int port;
    int socket_fd;
    int running;
} Server;

int server_init(Server *srv, int port);
int server_start(Server *srv);
void server_stop(Server *srv);

#endif
