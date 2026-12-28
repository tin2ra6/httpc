#include "include/request.h"
#include "include/constants.h"
#include "include/shared.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

int request_find_header(Request *req, const char *key, char *out,
                        size_t out_len) {
  for (size_t i = 0; i < req->headers_amount; i++) {
    Header *h = &req->headers[i];
    if (strcasecmp(h->key, key) == 0) {
      snprintf(out, out_len, "%s", h->value);
      return 0;
    }
  }

  return -1;
};

RequestStatus req_init(Request *req, int conn_fd, char *err_msg_buf,
                       size_t err_msg_buf_len) {
  memset(req, 0, sizeof(Request));

  char body_buf[MAX_BUF_SIZE];

  ssize_t bytes_read = read(conn_fd, body_buf, sizeof(body_buf) - 1);
  if (bytes_read < 0) {
    return ReqErrSys;
  }

  if (bytes_read == 0) {
    return ReqClosed;
  }

  body_buf[bytes_read] = '\0';

  char method_str[8];
  if (sscanf(body_buf, "%7s %" STR(MAX_REQUEST_PATH_CHARS) "s %15s", method_str,
             req->path, req->version) != 3) {
    snprintf(err_msg_buf, err_msg_buf_len, "Invalid status line\n");
    return ReqErrBad;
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
      snprintf(err_msg_buf, err_msg_buf_len, "Invalid headers\n");
      return ReqErrBad;
    }

    const char *val = colon + 1;
    while (*val == ' ' || *val == '\t')
      val++;

    size_t i = req->headers_amount++;
    snprintf(req->headers[i].key, sizeof(req->headers[i].key), "%.*s",
             (int)(colon - current_ch), current_ch);
    snprintf(req->headers[i].value, sizeof(req->headers[i].value), "%.*s",
             (int)(end - val), val);

    current_ch = end + 2;
  }

  if (req->method == Post || req->method == Put || req->method == Patch) {
    char content_length_header_val[20];
    int content_length_found = request_find_header(
        req, "Content-Length", content_length_header_val, 20);
    if (content_length_found != 0) {
      snprintf(err_msg_buf, err_msg_buf_len, BAD_MISSING_CONTENT_LENGTH_HEADER);
      return ReqErrBad;
    }
    int content_length = atoi(content_length_header_val);
    req->_content_length = content_length;
  }

  strncpy(req->body, current_ch, MAX_BODY_LEN);
  return ReqOk;
}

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
