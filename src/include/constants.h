#ifndef _HTTPC_CONSTANTS_H
#define _HTTPC_CONSTANTS_H

#include <stdint.h>

#define STR_(x) #x
#define STR(x) STR_(x)

#define MAX_BUF_SIZE UINT16_MAX
#define MAX_HEADERS_AMOUNT 64
#define MAX_HEADER_KEY_LEN 255
#define MAX_HEADER_VALUE_LEN 255
#define MAX_BODY_LEN 4096

#define MAX_REQUEST_PATH_CHARS 1023
#define MAX_REQUEST_PATH_LEN (MAX_REQUEST_PATH_CHARS + 1) // ... + '\0'

#define MAX_RESPONSE_BUFFER_LEN 8192

typedef uint16_t BodyBufType;

#endif
