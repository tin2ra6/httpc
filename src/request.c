#include "include/request.h"
#include "include/constants.h"
#include "include/http.h"
#include <stddef.h>
#include <string.h>
#include <unistd.h>

void req_init(Request *req, int conn_fd) {
  memset(req, 0, sizeof(Request));

  char body_buf[MAX_BUF_SIZE];

  size_t bytes_read = read(conn_fd, &body_buf, sizeof(body_buf) - 1);
  if (bytes_read > 0) {
    body_buf[bytes_read] = '\0';

    char first_line[1024] = {};
    const char *current_ch = body_buf;

    int counter = 0;
    while (counter < sizeof(first_line) - 1 && *current_ch != '\0' &&
           *current_ch != '\r' && *current_ch != '\n') {
      first_line[counter++] = *current_ch++;
    }

    first_line[counter] = '\0';

    char method_str[8];
    sscanf(first_line, "%7s %255s", method_str, req->path);
    req->method = _http_req_method_from_string(method_str);
    printf("method: %d\tpath: %s\n", req->method, req->path);
  }
}
