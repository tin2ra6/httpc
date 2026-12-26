#ifndef _HTTPC_CONSTANTS_H
#define _HTTPC_CONSTANTS_H

#define STR_(x) #x
#define STR(x) STR_(x)

#define MAX_BUF_SIZE UINT16_MAX
#define MAX_HEADERS_AMOUNT 255
#define MAX_HEADER_KEY_LEN 255
#define MAX_HEADER_VALUE_LEN 255

#define MAX_REQUEST_PATH_CHARS 1023
#define MAX_REQUEST_PATH_LEN (MAX_REQUEST_PATH_CHARS + 1) // ... + '\0'

#define BodyBufType uint16_t

#endif
