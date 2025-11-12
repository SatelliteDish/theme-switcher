#include <stdio.h>
#include <stdlib.h>

#include "themeSwitch.h"

// Function to generate .Xresources file
void generate_xresources(const Theme *theme, const char *output_file) {
    FILE *file = fopen(output_file, "w");
    if (!file) {
        perror("Failed to open .Xresources file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "*barColorActive: %s\n\n", theme->barColorActive);
    fprintf(file, "*barColorInactive: %s\n\n", theme->barColorInactive);

    for (int i = 0; i < NUM_COLORS; i++) {
        fprintf(file, "*color%d: %s\n", i, theme->colors[i]);
    }

    fclose(file);
    printf(".Xresources file generated at %s\n", output_file);
}

int main() {
  // Define a theme
  Theme solarized_dark = {
    .barColorActive = "#eb348c",
    .barColorInactive = "#9c0868",
    .colors = {
        "#33001A", // Dark cherry
        "#FF004D", // Vivid pink-red
        "#A80073", // Deep magenta
        "#FF3399", // Hot magenta-pink
        "#8000FF", // Electric purple
        "#BF40BF", // Bright fuchsia
        "#FF66FF", // Pastel pink-purple
        "#FFD6FF", // Light lilac
        "#660033", // Deep wine
        "#FF0066", // Neon rose
        "#BF0080", // Dark magenta
        "#FF99CC", // Soft pink
        "#9933CC", // Rich violet
        "#FF33CC", // Bright magenta-pink
        "#CC00FF", // Fluorescent purple
        "#FFCCE5"  // Blush pink
    }
  };

  // Path to .Xresources file
  const char *output_file = "/home/Michael/.Xresources";

  // Generate the .Xresources file
  generate_xresources(&solarized_dark, output_file);

  // Apply the .Xresources
  system("xrdb ~/.Xresources");
  printf(".Xresources applied with xrdb\n");

  return 0;
}

