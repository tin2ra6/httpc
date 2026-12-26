#include "httpc.h"
#include <signal.h>
#include <stdlib.h>

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

int main() {
  signal(SIGPIPE, SIG_IGN);

  Server server;
  server.port = 8080;

  int s_res = server_start(&server);
  if (s_res == -1) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
