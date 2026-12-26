#ifndef _HTTPC_REQUEST_H
#define _HTTPC_REQUEST_H

#include "constants.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum { Get, Post, Put, Patch, Delete, Options, INVALID } RequestMethod;

typedef enum {
  ReqErrSys, // System error. Error reason is in errno
  ReqErrBad, // Invalid request
             // Readable msg is written to err_msg_buf
             // and ready to be sent back to client
  ReqClosed,
  ReqOk
} RequestStatus;

typedef struct {
  char key[MAX_HEADER_KEY_LEN];
  char value[MAX_HEADER_VALUE_LEN];
} Header;

typedef struct Request {
  RequestMethod method;
  char path[MAX_REQUEST_PATH_LEN];
  char version[16];
  Header headers[MAX_HEADERS_AMOUNT];
  char body[MAX_BODY_LEN];
  size_t headers_amount;
} Request;

// Turns string representation of HTTP request method to RequestMethod enum
// values
RequestMethod _http_req_method_from_string(const char *method_str);

// Parses request body and fills up the fiels in Request.
RequestStatus req_init(Request *req, int conn_fd, char *err_msg_buf,
                       size_t err_msg_buf_len);

#endif
