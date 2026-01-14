#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>
#include <string.h>
#include "../include/file.h"
#include "../include/common.h"
#include "../include/parse.h"

void print_usage(char *argv[]) {
  printf("Usage: %s -n -f <database file>\n", argv[0]);
  printf("\t -n - create new database file\n");
  printf("\t -f - (required) path to database file\n");
}


int main(int argc, char *argv[])
{
  int c;
  bool newfile = false;

  char *usrinput = NULL;
  char *filepath = NULL;

  struct dbheader_t *header = malloc(sizeof(*header));
  printf("size of header created in main: %zu\n", sizeof(*header));



  while ((c = getopt(argc, argv, "nf:")) != -1) {
    switch (c) {
      case 'n':
        newfile = true;
        break;
      case 'f':
        usrinput = optarg;
        break;
      case '?':
        printf("Unknown Options -%c\n", c);
        break;
      default:
        return -1;

    }
  }


  if (usrinput == NULL) {
    printf("Filepath is a required argument\n");
      print_usage(argv);
  }

  char* extcheck = strstr(usrinput, ".db");
  if (extcheck == NULL){
    filepath = malloc(sizeof(usrinput)+sizeof(".db"));
    strcpy(filepath, usrinput);
    strcat(filepath, ".db");
  }
  else {
    filepath = usrinput;
  }



  if (newfile) {


    FILE* fd = create_db_file(filepath);

    create_db_header(&header);
    int writeTotal = fwrite(header, sizeof(*header), 1, fd);
    printf("Size of created header: %zu\n", sizeof(*header));
    if (writeTotal == 1){
      printf("struct written successfully\n");
    }
    int headerCheck = validate_db_header(fd, &header);
    if (headerCheck != writeTotal) {
      printf("Header not validated\n");
      return STATUS_ERROR;
    }

    fclose(fd);
    printf("everything ok!\n");
    return STATUS_SUCCESS;
  }

  printf("Newfile: %d\n", newfile);
  printf("Filepath: %s\n", filepath);

  return 0;
}
