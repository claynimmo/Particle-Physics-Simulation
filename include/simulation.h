#include <stdint.h>
#include "vector2.h"
#include "vector3.h"
#include "physics_object.h"

#ifndef SIMULATION
#define SIMULATION

void adjust_values(physics_object_t* objs, float dt, int nobjs);
void apply_values(physics_object_t* objs, int nobjs);
void resolve_collision(physics_object_t* a, physics_object_t* b);
int check_bounds(physics_object_t *a, physics_object_t *b);
void handle_border_collision(physics_object_t* o, int screen_w, int screen_h);
#endif