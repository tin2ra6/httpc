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

  // Timeout time for SO_RCVTIMEO in seconds.
  // Timeout will be disable if `timeout_secs` set to 0.
  uint8_t timeout_secs;
} Server;

// Returns -1 on errors
int server_start(Server *server);

#endif
