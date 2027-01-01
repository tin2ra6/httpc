#ifndef _HTTPC_REQUEST_H
#define _HTTPC_REQUEST_H

#include "constants.h"
#include "shared.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
  Head,
  Get,
  Post,
  Put,
  Patch,
  Delete,
  Options,
  INVALID
} RequestMethod;

typedef enum {
  ReqErrSys, // System error. Error reason is in errno
  ReqErrBad, // Invalid request
             // Readable msg is written to err_msg_buf
             // and ready to be sent back to client
  ReqClosed,
  ReqTimeout,
  ReqBodyTooLarge,
  ReqHeadersTooLarge,
  ReqOk
} RequestStatus;

typedef struct Request {
  RequestMethod method;
  char path[MAX_REQUEST_PATH_LEN];
  char version[16];
  Header headers[MAX_HEADERS_AMOUNT];
  StrKeyValuePair query_params[MAX_QUERY_PARAMS_COUNT];
  char body[MAX_BODY_LEN];
  size_t headers_amount;
  size_t query_params_count;
  size_t _content_length;
} Request;

// Turns string representation of HTTP request method to RequestMethod enum
// values
RequestMethod _http_req_method_from_string(const char *method_str);

int http_request_method_to_string(const RequestMethod method, char *out,
                                  size_t out_len);

// Parses request body and fills up the fiels in Request.
RequestStatus req_init(Request *req, char *body_buf, char *err_msg_buf,
                       size_t err_msg_buf_len);

// Iterates through request headers and writes a header value
// to `out`, if found.
// Returns 1 if header value found. 0 otherwise
int request_find_header(const Request *req, const char *key, char *out,
                        const size_t out_len);

// Search for a query param value in `Request.query_params` by key.
// Writes a found value to `out`.
// Returns 1 on success, 0 otherwise
int request_find_query_param(const Request *req, const char *key, char *out,
                             const size_t out_len);

RequestStatus request_read_all(int conn_fd, char *out_buf, size_t out_buf_len);

#endif
