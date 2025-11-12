#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <yaml.h>

#include "../include/config.h"


int main(int argc, char* argv[]) {

  char* conf_file;

  // Parse args
  int opt;
  while ((opt = getopt(argc, argv, "f:")) != -1) {
    switch (opt) {
      case 'f':
        conf_file = optarg;
        break;
    }
  }

  if(conf_file == NULL) {
    printf("No conf file provided\n");
    return 1;
  }

  config_t conf;
  if(parse_conf(conf_file, &conf) == 0) {
    printf("Len: %d\n", conf.hooks_l);
    for(u_int i = 0; i < conf.hooks_l; i++) {
      printf("Name: %s\n", conf.hooks[i].name);
      printf("Template Path: %s\n", conf.hooks[i].template_path);
      printf("Config Path: %s\n", conf.hooks[i].conf_path);
      printf("----------------------------------------\n");
    }

  } else {
    printf("Failed\n");
  }


  free(conf.hooks);
  return 0;
}

