#include "include/request.h"
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

int request_find_header(const Request *req, const char *key, char *out,
                        const size_t out_len) {
  for (size_t i = 0; i < req->headers_amount; i++) {
    if (strcasecmp(req->headers[i].key, key) == 0) {
      snprintf(out, out_len, "%s", req->headers[i].value);
      return 1;
    }
  }

  return 0;
};

int request_find_query_param(const Request *req, const char *key, char *out,
                             const size_t out_len) {
  for (size_t i = 0; i < req->query_params_count; i++) {
    if (strcasecmp(key, req->query_params[i].key) == 0) {
      snprintf(out, out_len, "%s", req->query_params[i].value);
      return 1;
    }
  }
  return 0;
}

RequestStatus request_read_all(int conn_fd, char *out_buf, size_t out_buf_len) {
  size_t total = 0;
  size_t need = 0;

  while (total < out_buf_len - 1) {
    ssize_t n = read(conn_fd, out_buf + total, out_buf_len - total - 1);

    if (n < 0) {
      if (errno == EINTR)
        continue;

      if (errno == EAGAIN || errno == EWOULDBLOCK) {
        return ReqTimeout;
      }

      return ReqErrSys;
    }

    if (n == 0)
      return ReqClosed;

    total += (size_t)n;
    out_buf[total] = '\0';

    char *headers_end = strstr(out_buf, "\r\n\r\n");
    if (!headers_end)
      continue;

    size_t body_offset = (size_t)(headers_end + 4 - out_buf);
    char *headers_str = strstr(out_buf, "\r\n") + 2;

    size_t content_length_value = 0;

    const char *content_length_needle = "\r\ncontent-length:";

    char *content_len_start =
        strcasestr(headers_str - 2, content_length_needle);

    if (content_len_start && content_len_start < headers_end) {
      char *cl_str = content_len_start + strlen(content_length_needle);
      while (*cl_str == ' ' || *cl_str == '\t')
        cl_str++;

      if (!isdigit((unsigned char)*cl_str))
        return ReqErrBad;

      char *end;
      unsigned long v = strtoul(cl_str, &end, 10);
      while (*end == ' ' || *end == '\t') {
        end++;
      }

      if (*end != '\r') {
        return ReqErrBad;
      }

      if (v > out_buf_len - 1 - body_offset) {
        return ReqBodyTooLarge;
      }

      content_length_value = v;
    }

    need = body_offset + content_length_value;
    if (total >= need) {
      return ReqOk;
    }
  }

  return ReqHeadersTooLarge;
}

RequestStatus req_init(Request *req, char *body_buf, char *err_msg_buf,
                       size_t err_msg_buf_len) {
  memset(req, 0, sizeof(Request));

  char method_str[8];
  if (sscanf(body_buf, "%7s %" STR(MAX_REQUEST_PATH_CHARS) "s %15s", method_str,
             req->path, req->version) != 3) {
    snprintf(err_msg_buf, err_msg_buf_len, "Invalid status line\n");
    return ReqErrBad;
  }

  if (strcmp(req->version, CURRENT_HTTP_VERSION) != 0) {
    snprintf(err_msg_buf, err_msg_buf_len, "Invalid HTTP version\n");
    return ReqErrBad;
  }

  char *params = strchr(req->path, '?');
  if (params) {
    *params = '\0';
    params++;

    size_t max = sizeof(req->query_params) / sizeof(req->query_params[0]);

    while (params) {
      char *next = strchr(params, '&');
      if (next) {
        *next = '\0';
        next++;
      }

      char *value = strchr(params, '=');
      if (value) {
        *value = '\0';
        value++;
      } else {
        value = "";
      }

      if (*params != '\0' && req->query_params_count < max) {
        StrKeyValuePair *query_param =
            &req->query_params[req->query_params_count++];
        snprintf(query_param->key, sizeof(query_param->key), "%s", params);
        snprintf(query_param->value, sizeof(query_param->value), "%s", value);
      }

      params = next;
    }
  }

  if (strncmp(req->version, "HTTP/", 5) != 0) {
    snprintf(err_msg_buf, err_msg_buf_len,
             "Invalid HTTP version or request path too long\n");
    return ReqErrBad;
  }

  req->method = _http_req_method_from_string(method_str);
  if (req->method == INVALID) {
    snprintf(err_msg_buf, err_msg_buf_len, "Invalid HTTP method\n");
    return ReqErrBad;
  }

  const char *current_ch = body_buf;
  current_ch += strcspn(current_ch, "\r\n"); // status line end
  if (strncmp(current_ch, "\r\n", 2) == 0)
    current_ch += 2;

  for (;;) {
    const char *end = strstr(current_ch, "\r\n");
    if (!end) {
      snprintf(err_msg_buf, err_msg_buf_len, "Invalid headers\n");
      return ReqErrBad;
    }

    if (end == current_ch)
      break; // empty line
    const char *colon = memchr(current_ch, ':', end - current_ch);
    if (!colon || req->headers_amount >= MAX_HEADERS_AMOUNT) {
      return ReqHeadersTooLarge;
    }

    const char *val = colon + 1;
    while (*val == ' ' || *val == '\t')
      val++;

    int key_len = (int)(colon - current_ch);
    int val_len = (int)(end - val);

    if (key_len >= (MAX_STR_MAP_KEY_LEN - 1) ||
        val_len >= (MAX_STR_MAP_VAL_LEN - 1)) {
      return ReqHeadersTooLarge;
    }

    size_t i = req->headers_amount++;
    snprintf(req->headers[i].key, sizeof(req->headers[i].key), "%.*s",
             (int)(colon - current_ch), current_ch);
    snprintf(req->headers[i].value, sizeof(req->headers[i].value), "%.*s",
             (int)(end - val), val);

    if (strcasecmp(req->headers[i].key, "content-length") == 0) {
      req->_content_length = strtoul(req->headers[i].value, NULL, 10);
    }

    current_ch = end + 2;
  }

  current_ch += 2;

  strncpy(req->body, current_ch, req->_content_length);
  return ReqOk;
}

RequestMethod _http_req_method_from_string(const char *method_str) {
  if (strcmp("HEAD", method_str) == 0) {
    return Head;
  } else if (strcmp("GET", method_str) == 0) {
    return Get;
  } else if (strcmp("POST", method_str) == 0) {
    return Post;
  } else if (strcmp("PUT", method_str) == 0) {
    return Put;
  } else if (strcmp("PATCH", method_str) == 0) {
    return Patch;
  } else if (strcmp("DELETE", method_str) == 0) {
    return Delete;
  } else if (strcmp("OPTIONS", method_str) == 0) {
    return Options;
  }

  return INVALID;
}

int http_request_method_to_string(const RequestMethod method, char *out,
                                  size_t out_len) {
  switch (method) {
  case Head:
    snprintf(out, out_len, "%s", "HEAD");
    break;
  case Get:
    snprintf(out, out_len, "%s", "GET");
    break;
  case Post:
    snprintf(out, out_len, "%s", "POST");
    break;
  case Patch:
    snprintf(out, out_len, "%s", "PATCH");
    break;
  case Put:
    snprintf(out, out_len, "%s", "PUT");
    break;
  case Delete:
    snprintf(out, out_len, "%s", "DELETE");
    break;
  case Options:
    snprintf(out, out_len, "%s", "OPTIONS");
    break;
  case INVALID:
    return -1;
  }

  return 0;
}
