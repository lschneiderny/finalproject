#include <bits/getopt_core.h>
#include <stdio.h>
#include <stdbool.h>
#include <getopt.h>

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
  char *filepath = NULL;
  FILE* fd;



  while ((c = getopt(argc, argv, "nf:")) != -1) {
    switch (c) {
      case 'n':
        newfile = true;
        break;
      case 'f':
        filepath = optarg;
        break;
      case '?':
        printf("Unknown Options -%c\n", c);
        break;
      default:
        return -1;

    }
  }

  if (filepath == NULL) {
    printf("Filepath is a required argument\n");
      print_usage(argv);
  }

  if (newfile) {

    create_db_file(filepath);

  }

  printf("Newfile: %d\n", newfile);
  printf("Filepath: %s\n", filepath);


}
