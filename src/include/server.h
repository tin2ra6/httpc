#ifndef _HTTPC_SERVER_H
#define _HTTPC_SERVER_H

#include "request.h"

#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

typedef struct {
  uint16_t port;
} Server;

// Returns -1 on errors
int server_start(Server *server);

#endif
