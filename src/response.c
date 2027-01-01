#include "include/response.h"

#include <string.h>

void response_init(Response *resp) {
  memset(resp, 0, sizeof(Response));
  resp->status_code = HTTP_OK;
}

int response_set_body(Response *resp, const char *body) {
  size_t body_len = strlen(body);
  if (body_len >= sizeof(resp->body)) {
    return -1;
  }

  memcpy(resp->body, body, body_len);
  return 0;
}

int response_add_header(Response *resp, const char *key, const char *value) {
  if (resp->headers_amount == MAX_HEADERS_AMOUNT) {
    return -1;
  }

  Header *header = &resp->headers[resp->headers_amount];

  size_t key_len = strlen(key);
  size_t value_len = strlen(value);

  if (key_len >= sizeof(header->key) || value_len >= sizeof(header->value)) {
    return -1;
  }

  if (strpbrk(key, "\r\n") || strpbrk(value, "\r\n")) {
    return -1;
  }

  memcpy(header->key, key, key_len + 1);
  memcpy(header->value, value, value_len + 1);
  resp->headers_amount++;
  return 0;
}

void response_add_status_code(Response *resp, ResponseStatusCode status_code) {
  resp->status_code = status_code;
}

int response_build(Response *resp, char *out, size_t out_size) {
  if (resp->status_code < 200) {
    resp->status_code = 200;
  }

  memset(out, 0, out_size);

  size_t offset = 0;
  {
    int n = snprintf(out + offset, out_size - offset, "HTTP/1.1 %d %s\r\n",
                     resp->status_code, http_reason(resp->status_code));

    if (n < 0 || (size_t)n >= out_size - offset) {
      return -1;
    }

    offset += n;
  }

  size_t header_count = 0;
  while (resp->headers_amount > header_count) {
    int n = snprintf(out + offset, out_size - offset, "%s: %s\r\n",
                     resp->headers[header_count].key,
                     resp->headers[header_count].value);
    if (n < 0 || (size_t)n >= out_size - offset) {
      return -1;
    }

    offset += n;
    header_count++;
  }

  int cl_written = snprintf(out + offset, out_size - offset,
                            "Content-Length: %zu\r\n", strlen(resp->body));
  if (cl_written < 0 || (size_t)cl_written >= out_size - offset) {
    return -1;
  }

  offset += cl_written;

  int space_bytes_written = snprintf(out + offset, out_size - offset, "\r\n");
  if (space_bytes_written < 0 ||
      (size_t)space_bytes_written >= out_size - offset) {
    return -1;
  }

  offset += space_bytes_written;

  if (!resp->_suppress_body) {
    int body_bytes_written =
        snprintf(out + offset, out_size - offset, "%s", resp->body);

    if (body_bytes_written < 0 ||
        (size_t)body_bytes_written >= out_size - offset) {
      return -1;
    }

    offset += body_bytes_written;
  }

  return (int)offset;
}

void response_bad_req(Response *resp) {
  response_add_status_code(resp, HTTP_BAD_REQUEST);
  response_set_body(resp, BAD_REQUEST_STR);
}

void response_internal_err(Response *resp) {
  response_add_status_code(resp, HTTP_INTERNAL_SERVER_ERROR);
  response_set_body(resp, INTERNAL_SERVER_ERROR_STR);
}

void response_headers_too_large(Response *resp) {
  response_add_status_code(resp, HTTP_HEADERS_TOO_LARGE);
  response_set_body(resp, HEADERS_TOO_LARGE_STR);
}

void response_content_too_large(Response *resp) {
  response_add_status_code(resp, HTTP_CONTENT_TOO_LARGE);
  response_set_body(resp, CONTENT_TOO_LARGE_STR);
}

void response_timeout(Response *resp) {
  response_add_status_code(resp, HTTP_REQUEST_TIMEOUT);
  response_set_body(resp, REQUEST_TIMEOUT_STR);
  response_add_header(resp, "Connection", "close");
}

const char *http_reason(const ResponseStatusCode code) {
  switch (code) {
  case HTTP_OK:
    return "OK";
  case HTTP_CREATED:
    return "Created";
  case HTTP_NO_CONTENT:
    return "No Content";
  case HTTP_MOVED_PERMANENTLY:
    return "Moved Permanently";
  case HTTP_FOUND:
    return "Found";
  case HTTP_NOT_MODIFIED:
    return "Not Modified";
  case HTTP_BAD_REQUEST:
    return "Bad Request";
  case HTTP_UNAUTHORIZED:
    return "Unauthorized";
  case HTTP_FORBIDDEN:
    return "Forbidden";
  case HTTP_NOT_FOUND:
    return "Not Found";
  case HTTP_METHOD_NOT_ALLOWED:
    return "Method Not Allowed";
  case HTTP_REQUEST_TIMEOUT:
    return "Request Timeout";
  case HTTP_LENGTH_REQUIRED:
    return "Length Required";
  case HTTP_CONTENT_TOO_LARGE:
    return "Content Too Large";
  case HTTP_URI_TOO_LONG:
    return "URI Too Long";
  case HTTP_HEADERS_TOO_LARGE:
    return "Request Header Fields Too Large";
  case HTTP_INTERNAL_SERVER_ERROR:
    return "Internal Server Error";
  case HTTP_NOT_IMPLEMENTED:
    return "Not Implemented";
  case HTTP_SERVICE_UNAVAILABLE:
    return "Service Unavailable";
  case HTTP_VERSION_NOT_SUPPORTED:
    return "HTTP Version Not Supported";
  }
  return "Unknown";
}
