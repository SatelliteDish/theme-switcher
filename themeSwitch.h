#define NUM_COLORS 16

typedef struct {
  char *barColorActive;
  char *barColorInactive;
  char *colors[NUM_COLORS];
} Theme;

void generate_xresources(const Theme *theme, const char *output_file);
