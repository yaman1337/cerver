#include <string.h>
#include <stdio.h>
#include "request.h"

void parse_request(const char *raw, Request *req) {
    sscanf(raw, "%7s %255s", req->method, req->path);

    char *header_start = strstr(raw, "\r\n");
    if (header_start) {
        header_start += 2;
        char *header_end = strstr(header_start, "\r\n\r\n");
        if (header_end) {
            int len = header_end - header_start;
            if (len >= MAX_HEADERS) len = MAX_HEADERS - 1;
            strncpy(req->headers, header_start, len);
            req->headers[len] = '\0';
            req->body = header_end + 4;
        } else {
            req->headers[0] = '\0';
            req->body = NULL;
        }
    } else {
        req->headers[0] = '\0';
        req->body = NULL;
    }
}
