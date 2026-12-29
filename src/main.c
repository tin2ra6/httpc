#include "httpc.h"
#include "include/request.h"
#include "include/response.h"
#include <signal.h>
#include <stdlib.h>

void IndexGet(const Request *req, Response *resp) {
  response_add_status_code(resp, HTTP_OK);
  response_set_body(resp, "Index ok");
}

void TestGet(const Request *req, Response *resp) {
  char task_out[128];
  int task_found =
      request_find_query_param(req, "task", task_out, sizeof(task_out));

  if (task_found) {
    printf("Task: %s\n", task_out);
  }

  response_add_status_code(resp, HTTP_OK);
  response_set_body(resp, "TEST RETURN!");
}

static const Route routes[] = {{Get, "/", IndexGet}, {Get, "/test", TestGet}};

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

int main() {
  signal(SIGPIPE, SIG_IGN);

  Server server;
  server.routes = routes;
  server.routes_count = sizeof(routes) / sizeof(routes[0]);
  server.timeout_secs = 5;
  server.port = 8080;

  int s_res = server_start(&server);
  if (s_res == -1) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
