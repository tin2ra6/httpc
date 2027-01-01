#ifndef _HTTPC_RESPONSE_H
#define _HTTPC_RESPONSE_H

#include "constants.h"
#include "shared.h"
#include "stdio.h"
#include <stdbool.h>

typedef enum {
  HTTP_OK = 200,
  HTTP_CREATED = 201,
  HTTP_NO_CONTENT = 204,

  HTTP_MOVED_PERMANENTLY = 301,
  HTTP_FOUND = 302,
  HTTP_NOT_MODIFIED = 304,

  HTTP_BAD_REQUEST = 400,
  HTTP_UNAUTHORIZED = 401,
  HTTP_FORBIDDEN = 403,
  HTTP_NOT_FOUND = 404,
  HTTP_METHOD_NOT_ALLOWED = 405,
  HTTP_REQUEST_TIMEOUT = 408,
  HTTP_LENGTH_REQUIRED = 411,
  HTTP_CONTENT_TOO_LARGE = 413,
  HTTP_URI_TOO_LONG = 414,
  HTTP_HEADERS_TOO_LARGE = 431,

  HTTP_INTERNAL_SERVER_ERROR = 500,
  HTTP_NOT_IMPLEMENTED = 501,
  HTTP_SERVICE_UNAVAILABLE = 503,
  HTTP_VERSION_NOT_SUPPORTED = 505,
} ResponseStatusCode;

typedef struct {
  ResponseStatusCode status_code;
  char body[4096];
  Header headers[MAX_HEADERS_AMOUNT];
  uint8_t headers_amount;
  bool _suppress_body;
} Response;

// Resets response fields
void response_init(Response *resp);

// Returns -1 if response body parameter length exceeds the limit
int response_set_body(Response *resp, const char *body);

// Returns -1 if header key or value is illegal
int response_add_header(Response *resp, const char *key, const char *value);

void response_add_status_code(Response *resp, ResponseStatusCode status_code);

// Builds a response string from `resp` parameter to `out` buffer.
// Buffer is set to zeroes before build.
// Returns amount of bytes that has been written
int response_build(Response *resp, char *out, size_t out_size);

// Returns a string representation of a response status code
const char *http_reason(const ResponseStatusCode code);

void response_bad_req(Response *resp);
void response_internal_err(Response *resp);
void response_headers_too_large(Response *resp);
void response_content_too_large(Response *resp);
void response_timeout(Response *resp);

#endif
