#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <yaml.h>

#include "../include/config.h"

typedef enum{
  DEFAULT,
  HOOKS_START, // Expecting hooks,
  HOOKS_IN,
  THEMES_START, // Expecting themes
  THEMES_IN,
} State;

int parse_hook(yaml_parser_t* parser, hook_t* hook);

int parse_conf(char* conf_path, config_t* conf) {
  FILE *fh = fopen(conf_path, "r");
  if(fh == NULL) {
    fputs("Failed to open file!\n", stderr);
  }

  // Initialize parser
  yaml_parser_t parser;
  if(!yaml_parser_initialize(&parser)) {
    fputs("Failed to initialize parser!\n", stderr);
  }

  yaml_parser_set_input_file(&parser, fh);

  int hooks_capacity = 4;
  conf->hooks = malloc(sizeof(hook_t) * hooks_capacity);
  int current_hook = 0;

  yaml_event_t  event;
  State state = DEFAULT;

  do {
    if (!yaml_parser_parse(&parser, &event)) {
      printf("Parser error %d\n", parser.error);
      return -1;
    }

    switch(event.type) {
      case YAML_NO_EVENT: puts("No event!"); break;
      /* Stream start/end */
      case YAML_STREAM_START_EVENT: puts("STREAM START"); break;
      case YAML_STREAM_END_EVENT:   puts("STREAM END");   break;
      /* Block delimeters */
      case YAML_DOCUMENT_START_EVENT: break;
      case YAML_DOCUMENT_END_EVENT:   break;
      case YAML_SEQUENCE_START_EVENT:
        if(state == HOOKS_START) {
          state = HOOKS_IN;
        }
        break;

      case YAML_SEQUENCE_END_EVENT:   puts("<b>End Sequence</b>");   break;
      case YAML_MAPPING_START_EVENT:
        puts("<b>Start Mapping</b>");
        if (state == HOOKS_IN) {
          hook_t hook;
          if (parse_hook(&parser, &hook) == 0) {
            conf->hooks[current_hook++] = hook;
            if (current_hook == hooks_capacity) {
              hooks_capacity *= 2;
              hook_t *tmp = realloc(conf->hooks, sizeof(hook_t) * hooks_capacity);
              if (!tmp) {
                fprintf(stderr, "Failed to grow hooks\n");
                yaml_parser_delete(&parser);
                fclose(fh);
                return -1;
              }
              conf->hooks = tmp;
            }
          }
        }
        break;

      case YAML_MAPPING_END_EVENT:    puts("<b>End Mapping</b>");    break;
      /* Data */
      case YAML_ALIAS_EVENT:  printf("Got alias (anchor %s)\n", event.data.alias.anchor); break;
      case YAML_SCALAR_EVENT:
        printf("Got scalar (value %s)\n", event.data.scalar.value);
        if(strcmp((char*)event.data.scalar.value, "hooks") == 0) {
          state = HOOKS_START;
        }


        break;
    }
    if(event.type != YAML_STREAM_END_EVENT)
      yaml_event_delete(&event);
  } while(event.type != YAML_STREAM_END_EVENT);
  yaml_event_delete(&event);

  conf->hooks_l = current_hook;

  /* Cleanup */
  yaml_parser_delete(&parser);
  fclose(fh);
  return 0;
}

int parse_hook(yaml_parser_t* parser, hook_t* hook) {
  yaml_event_t event;
  while(1) {
    // Get key
    if(!yaml_parser_parse(parser, &event)) {
      printf("Failed to parse event\n");
      return 1;
    }

    if(event.type == YAML_MAPPING_END_EVENT) {
      yaml_event_delete(&event);
      break;  // Done with this mapping
    }

    if(event.type != YAML_SCALAR_EVENT) {
      printf("Expected scalar key\n");
      yaml_event_delete(&event);
      return 1;
    } else {
      printf("Got key\n");
    }

    char* key = strdup((char*)event.data.scalar.value);
    yaml_event_delete(&event);

    // Get value
    if(!yaml_parser_parse(parser, &event)) {
      printf("Failed to parse value\n");
      free(key);
      return 1;
    }

    if(event.type != YAML_SCALAR_EVENT) {
      printf("Expected scalar value\n");
      free(key);
      yaml_event_delete(&event);
      return 1;
    } else {
      printf("Got Value\n");
    }

    char* value = (char*)event.data.scalar.value;
    int value_l = event.data.scalar.length;

    // Store in hook struct based on key
    if(strcmp(key, "name") == 0) {
      hook->name = strdup(value);
      hook->name_l = value_l;
    } else if(strcmp(key, "template") == 0) {
      hook->template_path = strdup(value);
      hook->template_path_l = value_l;
    } else if(strcmp(key, "config") == 0) {
      hook->conf_path = strdup(value);
      hook->conf_path_l = value_l;
    }

    free(key);
    yaml_event_delete(&event);
  }

  return 0;
}
