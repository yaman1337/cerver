#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "server.h"
#include "request.h"
#include "response.h"

#ifdef _WIN32
static void init_winsock() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
}
static void cleanup_winsock() {
    WSACleanup();
}
#else
#define init_winsock()
#define cleanup_winsock()
#endif

int server_init(Server *srv, int port) {
    init_winsock();

    srv->port = port;
    srv->running = 0;

    srv->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (srv->socket_fd < 0) {
        perror("socket failed");
        return -1;
    }

    int opt = 1;
    setsockopt(srv->socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(srv->socket_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind failed");
        return -1;
    }

    return 0;
}

int server_start(Server *srv) {
    if (listen(srv->socket_fd, MAX_CONNECTIONS) < 0) {
        perror("listen failed");
        return -1;
    }

    srv->running = 1;
    printf("Server running on http://localhost:%d\n", srv->port);

    while (srv->running) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        int client_fd = accept(srv->socket_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            continue;
        }

        char buffer[MAX_BUFFER] = {0};
        recv(client_fd, buffer, MAX_BUFFER - 1, 0);

        Request req;
        parse_request(buffer, &req);

        char response[MAX_BUFFER];
        build_response(&req, response, MAX_BUFFER);

        send(client_fd, response, strlen(response), 0);
        CLOSE_SOCKET(client_fd);
    }

    return 0;
}

void server_stop(Server *srv) {
    srv->running = 0;
    CLOSE_SOCKET(srv->socket_fd);
    cleanup_winsock();
}
