#include "../include/common.h"
#include <stdio.h>
#include "../include/file.h"
#include <string.h>
#include <stdlib.h>

FILE* create_file(char *fp, FILETYPE ft)
{
  char* dbPath;
  char* logPath;
  char* filePath;
  FILE* fd;

  switch (ft) {
    case DB:
      dbPath = fp;
      printf("dbPath: %s\n", dbPath);
      filePath = dbPath;
      break;
    case LOG:
      logPath = malloc(sizeof(fp) + 1);
      logPath = fp;
      strcat(logPath, ".txt");
      printf("logPath: %s\n", logPath);
      filePath = logPath;
      break;
    default:
      printf("INVALID FILETYPE");
  }

  fd = fopen(filePath, "w+");
  return fd;
}


