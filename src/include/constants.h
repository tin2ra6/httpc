#ifndef _HTTPC_CONSTANTS_H
#define _HTTPC_CONSTANTS_H

#include <stdint.h>

#define STR_(x) #x
#define STR(x) STR_(x)

#define MAX_BODY_LEN 4096
#define MAX_HEAD_SIZE 8192
#define MAX_REQUEST_SIZE (MAX_HEAD_SIZE + MAX_BODY_LEN + 1)

#define MAX_HEADERS_AMOUNT 64
#define MAX_QUERY_PARAMS_COUNT 128
#define MAX_REQUEST_PATH_CHARS 1023
#define MAX_REQUEST_PATH_LEN (MAX_REQUEST_PATH_CHARS + 1) // ... + '\0'
#define MAX_RESPONSE_BUFFER_LEN 8192

static const char *CURRENT_HTTP_VERSION = "HTTP/1.1";
static const char *BAD_REQUEST_STR = "Bad request";
static const char *CONTENT_TOO_LARGE_STR = "Content too large";
static const char *REQUEST_TIMEOUT_STR = "Request timeout";
static const char *INTERNAL_SERVER_ERROR_STR = "Internal server error\n";
static const char *HEADERS_TOO_LARGE_STR = "Headers too large\n";
static const char *MISSING_CONTENT_LENGTH_HEADER_STR =
    "Missing Content-Length header\n";

typedef uint16_t BodyBufType;

#endif
