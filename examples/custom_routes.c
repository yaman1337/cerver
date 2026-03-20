/*
 * Example: Custom Routes
 *
 * This shows how to extend cerver with custom routes.
 * Copy response.c and modify build_response() to add your routes.
 *
 * Build:
 *   make
 *
 * Run:
 *   ./cerver 8080
 *
 * Test:
 *   curl http://localhost:8080/
 *   curl http://localhost:8080/health
 *   curl http://localhost:8080/any-other-path
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/platform.h"
#include "../src/request.h"

#define MAX_BUFFER 4096
#define MAX_CONNECTIONS 10

void handle_client(int client_fd) {
    char buffer[MAX_BUFFER] = {0};
    recv(client_fd, buffer, MAX_BUFFER - 1, 0);

    Request req;
    parse_request(buffer, &req);

    printf("%s %s\n", req.method, req.path);

    char response[MAX_BUFFER];
    const char *body;
    int status = 200;

    if (strcmp(req.path, "/") == 0) {
        body = "<h1>Welcome!</h1>";
    } else if (strcmp(req.path, "/api/users") == 0) {
        body = "[{\"id\":1,\"name\":\"Alice\"}]";
    } else if (strcmp(req.path, "/health") == 0) {
        body = "{\"status\":\"healthy\"}";
    } else {
        body = "<h1>404</h1>";
        status = 404;
    }

    snprintf(response, MAX_BUFFER,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %zu\r\n"
        "\r\n"
        "%s",
        status, status == 200 ? "OK" : "Not Found",
        strlen(body), body
    );

    send(client_fd, response, strlen(response), 0);
    CLOSE_SOCKET(client_fd);
}

int main(int argc, char *argv[]) {
    int port = argc > 1 ? atoi(argv[1]) : 8080;

    #ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    #endif

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(port)
    };

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, MAX_CONNECTIONS);

    printf("Server on http://localhost:%d\n", port);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        handle_client(client_fd);
    }

    return 0;
}
