# httpc

<p align="center">
    <img src="https://skillicons.dev/icons?i=c" />
</p>

HTTP/1.1 server built from scratch on top of TCP sockets, with no third-party libraries.
The goal of the project is to simplify working with HTTP within the C language by providing a high-level API.

## Features

- Request and response struct types, providing simple way to work with data
- Static routing table: method + path → handler
- Simple to use response builder
- Almost zero heap memory usage

## Requirements

- A POSIX system (tested on Linux)
- `gcc`
- `make`

## Usage

`src/main.c` is an example of an app built with httpc.

### Handlers

A handler reads the request and fills the response:

```c
void HelloGet(const Request *req, Response *resp) {
  response_set_body(resp, "Hello");
}
```

Register handlers in a route table as `{method, path, handler}`:

```c
static const Route routes[] = {
    {Get, "/hello", HelloGet},
};
```

### Starting the server

```c
int main(void) {
  signal(SIGPIPE, SIG_IGN);

  Server server = {
      .port = 8080,
      .routes = routes,
      .routes_count = sizeof(routes) / sizeof(routes[0]),
      .timeout_secs = 5, // 0 disables the timeout
  };

  return server_start(&server) == -1 ? EXIT_FAILURE : EXIT_SUCCESS;
}
```

`server_start` blocks and serves one connection at a time. It returns `-1` on socket errors.

### SIGPIPE

Writing to a socket that the client has already closed raises `SIGPIPE`, which kills the process by default. httpc does not change signal handlers, so ignore it in your `main`. `write` then fails with `EPIPE` and the server keeps running.

`Content-Length` is added automatically.

## Project layout

```
src/
├── main.c        example app
├── server.c      sockets, accept loop, dispatch
├── request.c     request parsing
├── response.c    response building
├── httpc.h       common include
└── include/      headers and limits (constants.h)
```
