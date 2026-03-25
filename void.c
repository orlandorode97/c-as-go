#include <stdio.h>

typedef void (*Handler)(int, void *);

typedef struct {
  const char *addr;
  int port;
} ConnectCtx;

typedef struct {
  int code;
  const char *message;
} ErrorCtx;

void on_connect(int fd, void *ctx) {
  ConnectCtx *c = (ConnectCtx *)ctx;
  printf("connected fd=%d %s:%d\n", fd, c->addr, c->port);
}

void on_error(int fd, void *ctx) {
  ErrorCtx *e = (ErrorCtx *)ctx;
  printf("error    fd=%d code=%d msg=%s\n", fd, e->code, e->message);
}

int main(void) {
  ConnectCtx connect_ctx = {.addr = "127.0.0.1", .port = 8080};
  ErrorCtx error_ctx = {.code = 500, .message = "internal error"};

  Handler handlers[] = {on_connect, on_error};
  void *ctxs[] = {&connect_ctx, &error_ctx};
  size_t len = sizeof(handlers) / sizeof(handlers[0]);
  for (size_t i = 0; i < len; i++) {
    handlers[i](i, ctxs[i]);
  }
  return 0;
}
