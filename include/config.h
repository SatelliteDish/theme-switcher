#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
  char* name;
  int name_l;
  char* template_path;
  int template_path_l;
  char* conf_path;
  int conf_path_l;
} hook_t;

typedef struct {
  hook_t* hooks;
  int hooks_l;
} config_t;


int parse_conf(char* conf_path, config_t* conf);

#endif
