#ifndef CERVER_RESPONSE_H
#define CERVER_RESPONSE_H

#include "request.h"

void build_response(Request *req, char *buffer, int max_len);

#endif
