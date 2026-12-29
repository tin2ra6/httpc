#ifndef _HTTPC_SHARED_H
#define _HTTPC_SHARED_H

#include "constants.h"

#define MAX_STR_MAP_KEY_LEN 2048
#define MAX_STR_MAP_VAL_LEN MAX_STR_MAP_KEY_LEN
#define MAX_QUERY_PARAMS_COUNT 128

typedef struct {
  char key[MAX_STR_MAP_KEY_LEN];
  char value[MAX_STR_MAP_VAL_LEN];
} StrKeyValuePair;

typedef StrKeyValuePair Header;

#define BAD_MISSING_CONTENT_LENGTH_HEADER "Missing Content-Length header\n"

#endif
