#include "world.h"
#include <data.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <block.h>

void readTerminals(struct World *world) {
  char * filename = "data/terminalBlocks.txt";
  char buffer[256];
  FILE *fp = fopen(filename, "r");
  struct TerminalBlock terminal;
  if(fp) {
    while((fgets(buffer, 256, fp))!=NULL) {
      if (buffer[0] == '\0' || buffer[0] == '#' || buffer[0] == '\n') {
        World_add_terminal_block(world, terminal);
        printf("Added new terminal\n");
        continue;
      }

      char *key = strtok(buffer, "=");
      char *value = strtok(NULL, "=");

      if (key && value) {
        int len = strlen(value);
        value[len-1] = '\0';
        if (strcmp(key, "x") == 0) {
          int x = atoi(value);
          terminal.position.x = x;
        }
        else if (strcmp(key, "y") == 0) {
          int y = atoi(value);
          terminal.position.y = y;
        }
        else if (strcmp(key, "text") == 0) {
          strcpy(terminal.str, value);
        }
      }
    }
    fclose(fp);
  }
}

void readOutputs(struct World *world) {
  char * filename = "data/outputBlocks.txt";
  char buffer[256];
  FILE *fp = fopen(filename, "r");
  struct OutputBlock output;
  if(fp) {
    while((fgets(buffer, 256, fp))!=NULL) {
      if (buffer[0] == '\0' || buffer[0] == '#' || buffer[0] == '\n') {
        World_add_output_block(world, output);
        printf("Added new output\n");
        continue;
      }

      char *key = strtok(buffer, "=");
      char *value = strtok(NULL, "=");

      if (key && value) {
        int len = strlen(value);
        value[len-1] = '\0';
        if (strcmp(key, "x") == 0) {
          int x = atoi(value);
          output.position.x = x;
        }
        else if (strcmp(key, "y") == 0) {
          int y = atoi(value);
          output.position.y = y;
        }
        else if (strcmp(key, "color1") == 0) {
          int color1 = atoi(value);
          output.color1 = color1;
        }
        else if (strcmp(key, "color2") == 0) {
          int color2 = atoi(value);
          output.color2 = color2;
        }
        else if (strcmp(key, "colorsAmount") == 0) {
          int colorsAmount = atoi(value);
          output.colorsAmount = colorsAmount;
        }
        else if (strcmp(key, "bulletSpeed") == 0) {
          int bulletSpeed = atoi(value);
          output.bulletSpeed = bulletSpeed;
        }
        else if (strcmp(key, "direction") == 0) {
          int direction = atoi(value);
          output.direction = direction;
        }
        else if (strcmp(key, "reloadTime") == 0) {
          int reloadTime = atoi(value);
          output.reloadTime = reloadTime;
        }
      }
    }
    fclose(fp);
  }
}
