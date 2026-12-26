#include "include/request.h"
#include <strings.h>

RequestMethod _http_req_method_from_string(const char *method_str) {
  if (strcasecmp("GET", method_str) == 0) {
    return Get;
  } else if (strcasecmp("POST", method_str) == 0) {
    return Post;
  } else if (strcasecmp("PUT", method_str) == 0) {
    return Put;
  } else if (strcasecmp("PATCH", method_str) == 0) {
    return Patch;
  } else if (strcasecmp("DELETE", method_str) == 0) {
    return Delete;
  } else if (strcasecmp("OPTIONS", method_str) == 0) {
    return Options;
  }

  return INVALID;
}
