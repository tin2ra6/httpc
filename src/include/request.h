#ifndef _REQUEST_H
#define _REQUEST_H

#include "constants.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <arpa/inet.h>

typedef enum { Get, Post, Put, Patch, Delete, Options, INVALID } RequestMethod;

typedef enum {
  ReqErrSys, // System error. Error reason is in errno
  ReqErrBad, // Invalid request
             // Readable msg is written to err_msg_buf
             // and ready to be sent back to client
  ReqClosed,
  ReqOk
} RequestStatus;

typedef struct Request {
  RequestMethod method;
  char path[MAX_REQUEST_PATH_LEN];
  char version[16];
  char headers[MAX_HEADERS_AMOUNT][2][MAX_HEADER_VALUE_LEN];
  size_t headers_amount;
} Request;

// Parses request body and fills up the fiels in Request.
RequestStatus req_init(Request *req, int conn_fd, char *err_msg_buf,
                       size_t err_msg_buf_len);

#endif
