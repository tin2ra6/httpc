#ifndef _HTTPC_SHARED_H
#define _HTTPC_SHARED_H

#include "constants.h"

typedef struct {
  char key[MAX_HEADER_KEY_LEN];
  char value[MAX_HEADER_VALUE_LEN];
} Header;

#endif
