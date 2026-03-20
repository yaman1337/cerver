#include <stdio.h>
#include <string.h>
#include "response.h"

static const char *get_content_type(const char *path) {
    if (strstr(path, ".html")) return "text/html";
    if (strstr(path, ".css")) return "text/css";
    if (strstr(path, ".js")) return "application/javascript";
    if (strstr(path, ".json")) return "application/json";
    return "text/plain";
}

void build_response(Request *req, char *buffer, int max_len) {
    const char *body;
    int status = 200;
    const char *status_text = "OK";

    if (strcmp(req->path, "/") == 0) {
        body = "<html><body><h1>Hello from Cerver!</h1></body></html>";
    } else if (strcmp(req->path, "/health") == 0) {
        body = "{\"status\":\"ok\"}";
    } else {
        body = "<html><body><h1>404 Not Found</h1></body></html>";
        status = 404;
        status_text = "Not Found";
    }

    const char *content_type = get_content_type(req->path);
    if (strcmp(req->path, "/health") == 0) {
        content_type = "application/json";
    }

    int len = snprintf(buffer, max_len,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        status, status_text,
        content_type,
        strlen(body),
        body
    );

    if (len >= max_len) {
        buffer[max_len - 1] = '\0';
    }
}
