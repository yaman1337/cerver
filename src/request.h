#ifndef CERVER_REQUEST_H
#define CERVER_REQUEST_H

#define MAX_METHOD 8
#define MAX_PATH 256
#define MAX_HEADERS 1024

typedef struct {
    char method[MAX_METHOD];
    char path[MAX_PATH];
    char headers[MAX_HEADERS];
    char *body;
} Request;

void parse_request(const char *raw, Request *req);

#endif
