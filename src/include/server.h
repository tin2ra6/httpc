#ifndef _HTTPC_SERVER_H
#define _HTTPC_SERVER_H

#include "request.h"
#include "response.h"

#include <arpa/inet.h>
#include <stdbool.h>
#include <string.h>

typedef void (*Handler)(const Request *req, Response *resp);

typedef struct {
  RequestMethod method;
  char path[MAX_REQUEST_PATH_LEN];
  Handler handler;
} Route;

typedef struct {
  uint16_t port;
  const Route *routes;
  size_t routes_count;
} Server;

// Returns -1 on errors
int server_start(Server *server);

#endif
