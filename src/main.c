#include "httpc.h"
#include "include/response.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

void example_handler(const Request *req, Response *resp) {
  response_set_body(resp, "Yes");
  response_add_status_code(resp, HTTP_OK);
}

void example_post_handler(const Request *req, Response *resp) {
  response_set_body(resp, "Post yes");
  response_add_status_code(resp, HTTP_CREATED);
}

static const Route routes[] = {{Get, "/test", example_handler},
                               {Post, "/test", example_post_handler}};

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

int main() {
  signal(SIGPIPE, SIG_IGN);

  Server server;
  server.routes = routes;
  server.routes_count = sizeof(routes) / sizeof(routes[0]);
  server.port = 8080;

  int s_res = server_start(&server);
  if (s_res == -1) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
