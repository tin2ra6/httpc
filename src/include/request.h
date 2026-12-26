#ifndef _REQUEST_H
#define _REQUEST_H

#include "constants.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <arpa/inet.h>

typedef enum { Get, Post, Put, Patch, Delete, Options } RequestMethod;

typedef struct Request {
  RequestMethod method;
  char path[MAX_REQUEST_PATH_LEN];
  char version[16];
  char headers[MAX_HEADERS_AMOUNT][2][MAX_HEADER_VALUE_LEN];
  size_t headers_amount;
} Request;

void req_init(Request *req, int conn_fd);

#endif
