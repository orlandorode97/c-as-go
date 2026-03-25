#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alias CommandFn
typedef void (*CommandFn)(void *ctx);

// Alias ParseFn
typedef void (*ParseFn)(void *ctx, int argc, char *argv[]);

typedef struct {
  CommandFn fn;
  ParseFn parse;
  void *ctx;
  const char *name;
} Command;

typedef struct {
  int port;
  int workers;
} Serve;

typedef struct {
  char *dsn;
  int dry_run;
} Migrate;

typedef struct {
  char *host;
  int timeout_s;
} Ping;

void serve(void *ctx) {
  Serve *s = (Serve *)ctx;
  printf("serve: port=%d workers=%d\n", s->port, s->workers);
}

void migrate(void *ctx) {
  Migrate *m = (Migrate *)ctx;
  printf("migrate: dsn=%s dry_run=%d\n", m->dsn, m->dry_run);
}

void ping(void *ctx) {
  Ping *p = (Ping *)ctx;
  printf("ping: host=%s timeout_s=%d\n", p->host, p->timeout_s);
}

void parse_serve(void *ctx, int argc, char *argv[]) {
  if (argc != 6) {
    fprintf(stderr, "usage: ./app serve --port <n> --workers <n>\n");
    exit(1);
  }

  Serve *s = (Serve *)ctx;
  s->port = atoi(argv[3]);
  s->workers = atoi(argv[5]);
}

void parse_migrate(void *ctx, int argc, char *argv[]) {
  if (argc != 6) {
    fprintf(stderr, "usage: ./app migrate --dsn <s> --dry_run <0/1>\n");
    exit(1);
  }

  Migrate *m = (Migrate *)ctx;
  m->dsn = argv[3];
  m->dry_run = atoi(argv[5]);
}
void parse_ping(void *ctx, int argc, char *argv[]) {
  if (argc != 6) {
    fprintf(stderr, "usage: ./app ping --host <s> --timeout <d>s\n");
    exit(1);
  }

  Ping *p = (Ping *)ctx;
  p->host = argv[3];
  p->timeout_s = atoi(argv[5]);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("usage: ./app <command>\n");
    return 1;
  }

  Serve s = {.port = 8080, .workers = 1};
  Migrate m = {.dsn = "", .dry_run = 0};
  Ping p = {.host = "", .timeout_s = 5};

  Command commands[] = {
      {.fn = serve, .name = "serve", .parse = parse_serve, .ctx = &s},
      {.fn = migrate, .name = "migrate", .parse = parse_migrate, .ctx = &m},
      {.fn = ping, .name = "ping", .parse = parse_ping, .ctx = &p},
  };

  const char *command = argv[1];

  size_t len = sizeof(commands) / sizeof(commands[0]);
  for (size_t i = 0; i < len; i++) {
    if (strcmp(command, commands[i].name) == 0) {
      commands[i].parse(commands[i].ctx, argc, argv);
      commands[i].fn(commands[i].ctx);
      return 0;
    }
  }

  printf("error: unknown command '%s'\navailable: serve, migrate, ping\n",
         command);
  return 1;
}
