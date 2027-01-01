#include "httpc.h"
#include "include/response.h"
#include <signal.h>
#include <stdlib.h>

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

void IndexPost(const Request *req, Response *resp) {
  printf("body: '%s'\n", req->body);
  response_add_status_code(resp, HTTP_CREATED);
}

static const Route routes[] = {{Post, "/", IndexPost}, {Get, "/test", TestGet}};

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

int main() {
  signal(SIGPIPE, SIG_IGN);

  Server server = {.routes = routes,
                   .routes_count = sizeof(routes) / sizeof(routes[0]),
                   .timeout_secs = 5,
                   .port = 8080};

  int s_res = server_start(&server);
  return s_res == -1 ? EXIT_FAILURE : EXIT_SUCCESS;
}
