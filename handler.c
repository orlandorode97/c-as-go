#include <stdio.h>

typedef void (*Handler)(int, const char *);

void on_connect(int fd, const char *addr) {
  printf("Connected to %s (fd: %d)\n", addr, fd);
}

void on_disconnect(int fd, const char *addr) {
  printf("Disconnected from %s (fd: %d)\n", addr, fd);
}

void on_error(int fd, const char *addr) {
  printf("Error from %s (fd: %d)\n", addr, fd);
}

int main(void) {
  Handler table[] = {on_connect, on_disconnect, on_error};
  size_t len = sizeof(table) / sizeof(table[0]);

  for (size_t i = 0; i < len; i++) {
    table[i](i, "127.0.0.1");
  }
  return 0;
}
