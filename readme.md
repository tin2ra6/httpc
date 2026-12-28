# httpc

<p align="center">
    <img src="https://skillicons.dev/icons?i=c" />
</p>

`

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

## Build and run

```sh
git clone https://github.com/tin2ra6/httpc
cd httpc
mkdir -p bin
make run
```

```sh
curl -i http://127.0.0.1:8080/test
```

```http
HTTP/1.1 201 Created
Content-Length: 3

Yes
```

## Adding a route

Write a handler and register it in the `routes` table in `src/main.c`:

```c
void hello_handler(const Request *req, Response *resp) {
  response_add_status_code(resp, HTTP_OK);
  response_add_header(resp, "Content-Type", "text/plain");
  response_set_body(resp, "Hello");
}

static const Route routes[] = {
    {Get, "/test", example_handler},
    {Get, "/hello", hello_handler},
};
```

## Project layout

```
src/
├── main.c        entry point and routes
├── server.c      sockets, accept loop, dispatch
├── request.c     request parsing
├── response.c    response building
├── httpc.h       common include
└── include/      headers and limits (constants.h)
```
