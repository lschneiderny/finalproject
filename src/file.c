#include "../include/common.h"
#include <stdio.h>
#include "../include/file.h"
#include <string.h>
#include <stdlib.h>

FILE* create_db_file(char* fp) {

  FILE* fd = fopen(fp, "w+");
  if (fd == NULL){
    printf("FAILED TO CREATE FILE\n");
  }


  return fd;
}
