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



void print_db_header(char* fn, char* headerName, dbheader_t **headerOut)
{
  dbheader_t header;
  dbheader_t *headerptr = *headerOut;
  header = *headerptr;
  printf("\n  PRINT dbheader_t %s in \n  %s\n",headerName,fn);
  printf("--------------------------------\n");
  printf("  header.version %i\n", header.version);
  printf("  header.count %hu\n", header.count);
  printf("  header.magic %i\n", header.magic);
  printf("  header.filesize %i\n", header.filesize);
  printf("--------------------------------\n");

}

int create_db_header(dbheader_t **headerOut)
{
  dbheader_t *header = calloc(1, sizeof(dbheader_t));

  header->version = 0x1;
  header->count = 0;
  header->magic = HEADER_MAGIC;
  header->filesize = sizeof(dbheader_t);
  headerOut = &header;
  return STATUS_SUCCESS;
}

int validate_db_header(FILE* fd, dbheader_t **headerOut)
{
  size_t byteVerify;
  int eofTest;
  dbheader_t *headerVal = *headerOut;
  dbheader_t header = *headerVal;

  byteVerify = fread(&headerVal, sizeof(*headerVal), 1, fd);
  eofTest = feof(fd);

  return eofTest;
}

int read_employees(FILE* fd, dbheader_t *, employee_t **employeesOut);

int output_file(FILE* fd, dbheader_t *, employee_t *employees);
  if (eof;
