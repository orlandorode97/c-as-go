#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef enum : uint8_t {
  LOG_INFO = 0,
  LOG_WARN,
  LOG_ERROR,
} LogLevel;

typedef struct {
  uint32_t timestamp;
  LogLevel level;
  uint8_t message_len;
  char message[256];
} __attribute__((packed)) LogEntry;

void print_entry(LogEntry *entry) {
  char *level_str = (entry->level == LOG_INFO)   ? "INFO"
                    : (entry->level == LOG_WARN) ? "WARN"
                                                 : "ERROR";
  printf("[%s] %u %s\n", level_str, entry->timestamp, entry->message);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <log_file>\n", argv[0]);
    return 1;
  }

  char *action = argv[1];

  if (strcmp(action, "read") == 0) {
    FILE *file = fopen("log.bin", "rb");
    if (file == NULL) {
      perror("Unable to open log file");
      return 1;
    }

    LogEntry entry;
    while (fread(&entry, sizeof(LogEntry), 1, file) == 1) {
      print_entry(&entry);
    }

    if (ferror(file)) {
      perror("fread");
      fclose(file);
      return 1;
    }
    fclose(file);
  } else if (strcmp(action, "write") == 0) {
    FILE *file = fopen("log.bin", "wb");
    if (file == NULL) {
      perror("Unable to open log file");
      return 1;
    }

    LogEntry entry[] = {{.timestamp = 1633040000,
                         .level = LOG_INFO,
                         .message_len = strlen("servidor iniciado"),
                         .message = "servidor iniciado"},
                        {.timestamp = 1633040000,
                         .level = LOG_WARN,
                         .message_len = strlen("conexcion inestable"),
                         .message = "conexcion inestable"},
                        {.timestamp = 1633040000,
                         .level = LOG_ERROR,
                         .message_len = strlen("timeout en base de datos"),
                         .message = "timeout en base de datos"}};
    size_t len = sizeof(entry) / sizeof(LogEntry);
    for (size_t i = 0; i < len; i++) {
      size_t n = fwrite(&entry[i], sizeof(LogEntry), 1, file);
      if (n != 1) {
        perror("fwrite");
        fclose(file);
        return 1;
      }
    }
    fclose(file);
  } else {
    printf("Unknown action: %s\n", action);
    return 1;
  }

  return 0;
}
