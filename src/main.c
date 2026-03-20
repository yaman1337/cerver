#include <stdio.h>
#include <stdlib.h>
#include "server.h"

int main(int argc, char *argv[]) {
    int port = 8080;

    if (argc > 1) {
        port = atoi(argv[1]);
    }

    Server srv;

    if (server_init(&srv, port) < 0) {
        fprintf(stderr, "Failed to initialize server\n");
        return 1;
    }

    server_start(&srv);
    server_stop(&srv);

    return 0;
}
