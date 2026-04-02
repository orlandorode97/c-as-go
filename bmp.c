#include <stdint.h>
#include <stdio.h>

typedef struct {
  uint8_t signature[2]; // "BM"
  uint32_t file_size;
  uint16_t reserved1;
  uint16_t reserved2;
  uint32_t pixel_offset;
} __attribute__((packed)) BMPFileHeader;

typedef struct {
  uint32_t header_size;
  int32_t width;
  int32_t height;
  uint16_t color_planes;
  uint16_t bits_per_pixel;
  uint32_t compression;
  uint32_t image_size;
  int32_t x_pixels_per_meter;
  int32_t y_pixels_per_meter;
  uint32_t colors_in_table;
  uint32_t important_colors;
} __attribute__((packed)) BMPDIBHeader;

int main(void) {
  printf("size BMPDIHeader: %zu\n", sizeof(BMPDIBHeader));
  printf("size BMPFileHeader: %zu\n", sizeof(BMPFileHeader));

  return 0;
}
