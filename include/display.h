#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL3/SDL.h>

#ifndef DISPLAY
#define DISPLAY

#define MAX_RADIUS 64
bool open_window();
void close_window();
void get_window_size(int *width, int *height);
void reset_display();
void update_display();
void render_particle(int x, int y, int r);
bool should_quit();
#endif