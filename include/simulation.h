#include <stdint.h>
#include "vector2.h"
#include "vector3.h"
#include "physics_object.h"

#ifndef SIMULATION
#define SIMULATION

void apply_velocity(physics_object_t* objs, int n_objs, long delta_time);

#endif