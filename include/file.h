#ifndef FILE_H
#define FILE_H
#include <stdio.h>

typedef enum{
  DB,
  LOG
}FILETYPE;

FILE* create_file(char* fp, FILETYPE ft);

#endif
