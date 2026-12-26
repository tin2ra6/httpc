#include "include/request.h"
#include "include/constants.h"
#include "include/http.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void _skip_empty_lines(const char **ptr) {
  while (**ptr == '\r' || **ptr == '\n') {
    (*ptr)++;
  }
}

void req_init(Request *req, int conn_fd) {
  memset(req, 0, sizeof(Request));

  char body_buf[MAX_BUF_SIZE];

  ssize_t bytes_read = read(conn_fd, body_buf, sizeof(body_buf) - 1);
  if (bytes_read > 0) {
    body_buf[bytes_read] = '\0';

    printf("%s\n\n\n", body_buf);

    char method_str[8];
    if (sscanf(body_buf, "%7s %1023s %15s", method_str, req->path,
               req->version) != 3) {
      perror("Invalid HTTP request");
      return;
    }

    req->method = _http_req_method_from_string(method_str);
    const char *current_ch = body_buf;
    current_ch += strcspn(current_ch, "\r\n"); // status line end
    if (strncmp(current_ch, "\r\n", 2) == 0)
      current_ch += 2;

    for (;;) {
      if (*current_ch == '\r' && *(current_ch + 1) == '\n') {
        break;
      }

      char header_key[MAX_HEADER_KEY_LEN];
      char header_value[MAX_HEADER_VALUE_LEN];

      size_t key_len = 0;
      while (*current_ch != ':') {
        header_key[key_len++] = *current_ch++;
      }
      header_key[key_len] = '\0';

      current_ch += 2; // ': '

      size_t value_len = 0;
      while (*current_ch != '\r' && *current_ch != '\n') {
        header_value[value_len++] = *current_ch++;
      }
      header_value[value_len] = '\0';

      strncpy(req->headers[req->headers_amount][0], header_key, key_len);
      strncpy(req->headers[req->headers_amount][1], header_value, value_len);

      current_ch += 2; // skip '\r\n'

      printf("Added %s: %s\n", req->headers[req->headers_amount][0],
             req->headers[req->headers_amount][1]);
      req->headers_amount += 1;
    }

    printf("parsed %zu headers\n", req->headers_amount);
  }
}
