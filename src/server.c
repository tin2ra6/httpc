#include "./include/server.h"
#include "errno.h"
#include "include/constants.h"
#include "include/request.h"
#include "include/response.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int _write_all(int fd, const char *buf, size_t len) {
  while (len > 0) {
    ssize_t wrote = write(fd, buf, len);
    if (wrote < 0) {
      if (errno == EINTR)
        continue;
      return -1;
    }

    buf += wrote;
    len -= (size_t)wrote;
  }

  return 0;
}

void _server_route_dispatch(const Server *server, const Request *req,
                            Response *resp) {
  bool path_found = false;

  for (int i = 0; i < server->routes_count; i++) {
    const Route *route = &server->routes[i];
    if (strcmp(route->path, req->path) == 0) {
      path_found = true;

      if (route->method == req->method) {
        route->handler(req, resp);
        return;
      }

      if (req->method == Head && route->method == Get) {
        route->handler(req, resp);
        resp->_suppress_body = true;
        return;
      }
    }
  }

  response_add_status_code(resp, path_found ? HTTP_METHOD_NOT_ALLOWED
                                            : HTTP_NOT_FOUND);
}

int server_start(Server *server) {
  int s = socket(AF_INET, SOCK_STREAM, 0);
  if (s == -1) {
    perror("socket");
    return -1;
  }

  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(server->port);

  int y = 1;
  if (setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &y, sizeof(y)) < 0) {
    perror("setsockopt");
    close(s);
    return -1;
  }

  int bind_res = bind(s, (struct sockaddr *)&addr, sizeof(addr));
  if (bind_res != 0) {
    perror("bind");
    close(s);
    return -1;
  }

  int listen_res = listen(s, SOMAXCONN);
  if (listen_res != 0) {
    perror("listen");
    close(s);
    return -1;
  }

  for (;;) {
    Request req;
    int sock_fd = accept(s, NULL, NULL);
    if (sock_fd < 0) {
      perror("accept");
      continue;
    }

    if (server->timeout_secs > 0) {
      struct timeval t = {
          .tv_sec = server->timeout_secs,
      };
      if (setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof(t)) < 0) {
        perror("setsockopt");
        close(s);
        return -1;
      }
    }

    char err_msg_buf[255];
    RequestStatus init_status =
        req_init(&req, sock_fd, err_msg_buf, sizeof(err_msg_buf));

    Response resp;
    response_init(&resp);
    char out_buf[8192];

    switch (init_status) {
    case ReqErrSys:
      perror("req_init");
      response_add_status_code(&resp, HTTP_INTERNAL_SERVER_ERROR);
      response_add_header(&resp, "Content-Type", "text/plain");
      response_set_body(&resp, INTERNAL_SERVER_ERROR_STR);
      break;
    case ReqErrBad:
      printf("%s\n", err_msg_buf);
      if (strcmp(err_msg_buf, HEADERS_TOO_LARGE_STR) == 0) {
        response_add_status_code(&resp, HTTP_HEADERS_TOO_LARGE);
      } else {
        response_add_status_code(&resp, HTTP_BAD_REQUEST);
      }

      response_add_header(&resp, "Content-Type", "text/plain");
      response_set_body(&resp, err_msg_buf);
      break;
    case ReqTimeout:
      response_add_status_code(&resp, HTTP_REQUEST_TIMEOUT);
      response_add_header(&resp, "Connection", "close");
      break;
    case ReqClosed:
      close(sock_fd);
      continue;
    case ReqOk:
      _server_route_dispatch(server, &req, &resp);
      break;
    }

    printf("%d %-20s -> %d\n", req.method, req.path, resp.status_code);

    int len = response_build(&resp, out_buf, sizeof(out_buf));
    if (len == -1) {
      printf("exceeded build response `out_buf` size");

      response_set_body(&resp, INTERNAL_SERVER_ERROR_STR);
      response_add_status_code(&resp, HTTP_INTERNAL_SERVER_ERROR);
      response_build(&resp, out_buf, sizeof(out_buf));

      int write_res = _write_all(sock_fd, INTERNAL_SERVER_ERROR_STR,
                                 strlen(INTERNAL_SERVER_ERROR_STR));
      if (write_res < 0) {
        perror("write");
      }
    } else if (len >= 0 && _write_all(sock_fd, out_buf, (size_t)len) < 0) {
      perror("write");
    }

    close(sock_fd);
  }

  close(s);
  return 0;
}
