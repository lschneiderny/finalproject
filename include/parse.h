#ifndef PARSE_H
#define PARSE_H

#define HEADER_MAGIC 0x4c4c4144

#include <stdio.h>

typedef struct{
	unsigned int magic;
	unsigned short version;
	unsigned short count;
	unsigned int filesize;
}dbheader_t;

typedef struct{
	char name[256];
	char address[256];
	unsigned int hours;
}employee_t;

typedef struct{
  dbheader_t header;
  employee_t employee;
}dbfile_t;

typedef struct{
  char* fn;
  char* msg;
  dbheader_t header;
}debugHeader;

void print_db_header(char* fn, char* headerName, dbheader_t **headerOut);
int create_db_header(dbheader_t **headerOut);
int validate_db_header(FILE* fd, dbheader_t **headerOut);
int read_employees(FILE* fd, dbheader_t *, employee_t **employeesOut);
int output_file(FILE* fd, dbheader_t *, employee_t *employees);


#endif
