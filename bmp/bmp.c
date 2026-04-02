#include <stdint.h>
#include <stdio.h>

typedef struct {
  uint8_t signature[2];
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

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <bmp_file>\n", argv[0]);
    return 1;
  }
  char *filename = argv[1];

  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  BMPFileHeader file_header;
  size_t n = fread(&file_header, sizeof(BMPFileHeader), 1, file);
  if (n != 1) {
    if (feof(file)) {
      fclose(file);
      fprintf(stderr, "Unexpected end of file\n");
      return 1;
    }
    fclose(file);
    perror("Error reading file header");
    return 1;
  }
  if (file_header.signature[0] != 'B' || file_header.signature[1] != 'M') {
    fclose(file);
    fprintf(stderr, "Not a BMP file\n");
    return 1;
  }

  BMPDIBHeader dib_header;
  n = fread(&dib_header, sizeof(BMPDIBHeader), 1, file);
  if (n != 1) {
    if (feof(file)) {
      fclose(file);
      fprintf(stderr, "Unexpected end of file\n");
      return 1;
    }
    fclose(file);
    return 1;
  }

  printf("file_size: %u\npixel_offset: %u\nwidth: %d\nheight: "
         "%d\nbits_per_pixel: %u\n",
         file_header.file_size, file_header.pixel_offset, dib_header.width,
         dib_header.height, dib_header.bits_per_pixel);
  printf("header_size: %u\n", dib_header.header_size);

  fclose(file);

  return 0;
}
