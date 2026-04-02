#include <stdint.h>
#include <stdio.h>

struct DSNHeader {
  uint16_t id;      // short int
  uint8_t flags_hi; // char
  uint8_t flags_lo; // char
  uint16_t qdcount; // short int
  uint16_t ancount; // short int
  uint16_t nscount; // short int
  uint16_t arcount; // short int
  uint32_t
};

struct __attribute__((packed)) DSNHeaderPacked {
  uint16_t id;      // short int
  uint8_t flags_hi; // char
  uint8_t flags_lo; // char
  uint16_t qdcount; // short int
  uint16_t ancount; // short int
  uint16_t nscount; // short int
  uint16_t arcount; // short int
};

int main(void) {
  printf("sizeof: %zu\n", sizeof(struct DSNHeader));
  printf("sizeof packed: %zu\n", sizeof(struct DSNHeaderPacked));

  return 0;
}
