#ifndef _REQUEST_H
#define _REQUEST_H

#include "constants.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <arpa/inet.h>

typedef enum {
    Get, Post,
    Put, Patch,
    Delete, Options
} RequestMethod ;

typedef struct Request {
  RequestMethod method;
  char path[MAX_REQUEST_PATH_LEN];
} Request;

void req_init(Request *req, int conn_fd);

#endif
