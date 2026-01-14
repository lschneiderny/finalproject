#ifndef PARSE_H
#define PARSE_H

#define HEADER_MAGIC 0x4c4c4144

#include <stdio.h>

struct dbheader_t {
	unsigned int magic;
	unsigned short version;
	unsigned short count;
	unsigned int filesize;
};

struct employee_t {
	char name[256];
	char address[256];
	unsigned int hours;
};

struct dbheader {
  struct dbheader_t header;
  struct employee_t employee;
};

int create_db_header(struct dbheader_t **headerOut);
int validate_db_header(FILE* fd, struct dbheader_t **headerOut);
int read_employees(FILE* fd, struct dbheader_t *, struct employee_t **employeesOut);
int output_file(FILE* fd, struct dbheader_t *, struct employee_t *employees);


#endif
