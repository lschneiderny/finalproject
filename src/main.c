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
  printf("usage: %s -n -f <database file>\n", argv[0]);
  printf("\t -n - create new database file\n");
  printf("\t -f - (required) path to database file\n");
}


int main(int argc, char *argv[])
{
  int c;
  bool newfile = false;

  char *usrinput = NULL;
  char *filepath = NULL;

  FILE* dbFile;
  FILE* logFile;

  dbheader_t header;
  dbheader_t *headerPointer = &header;
  dbheader_t **headerData = &headerPointer;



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
    filepath = malloc(sizeof(usrinput) + sizeof(".db"));
    filepath = usrinput;
    strcat(filepath, ".db");
  }
  else {
    filepath = malloc(sizeof(usrinput));
    filepath = usrinput;
  }

  if (newfile) {

    dbFile = create_file(filepath, DB);
    create_db_header(&headerPointer);
    size_t writeTotal = fwrite(&headerPointer, sizeof(*headerPointer), 1, dbFile);

    if (writeTotal == 1){
      printf("struct written successfully\n");
    }
    *headerData = &header;
    size_t headerCheck = validate_db_header(dbFile, &headerPointer);

    if (headerCheck != writeTotal) {
      printf("Header not validated\n");
      return STATUS_ERROR;
    }

    fclose(dbFile);
    printf("everything ok!\n");
    return STATUS_SUCCESS;
  }

  printf("Newfile: %d\n", newfile);
  printf("Filepath: %s\n", filepath);

  return 0;
}
