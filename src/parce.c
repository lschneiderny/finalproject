#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#include "../include/common.h"
#include "../include/parse.h"
#include <stdio.h>
#define HEADER_MAGIC 0x4c4c4144
#define NAME_LEN 256
#define ADDRESS_LEN 256





int create_db_header(struct dbheader_t **headerOut)
{
  printf("sizeof **headerOut into create: %zu\n", sizeof(**headerOut));
  struct dbheader_t *header = calloc(1, sizeof(struct dbheader_t));
  if (header == NULL) {
    printf("failed to create header\n");
  }
  printf("sizeof *header after calloc in create: %zu\n", sizeof(*header));

  header->version = 0x1;
  header->count = 0;
  header->magic = HEADER_MAGIC;
  header->filesize = sizeof(struct dbheader_t);

  printf("sizeof *header after changing values: %zu\n", sizeof(*header));

  **headerOut = *header;
  printf("sizeof *headerOut at the end of create: %zu\n", sizeof(headerOut));

  return STATUS_SUCCESS;
}

int validate_db_header(FILE* fd, struct dbheader_t **headerOut)
{
  size_t byteVerify;
  printf("sizeof **headerout arg in val: %zu\n", sizeof(**headerOut));
  struct dbheader_t *header = *headerOut;
  if (header == NULL) {
    printf("failed to create header\n");
  }
  printf("sizeof *header in val: %zu\n", sizeof(*header));

  printf("%zu\n", sizeof(*header));
  byteVerify = fread(&header->magic, sizeof(char), 1, fd);

  if (byteVerify != sizeof(*header)) {
    printf("Something Wrong\n");
    printf("%zu\n", byteVerify);

    return STATUS_ERROR;
  }
  printf("%zu\n", byteVerify);
  return byteVerify;
}

int read_employees(FILE* fd, struct dbheader_t *, struct employee_t **employeesOut);

int output_file(FILE* fd, struct dbheader_t *, struct employee_t *employees);
