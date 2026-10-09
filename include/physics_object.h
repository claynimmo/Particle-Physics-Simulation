#include <stdint.h>
#include "vector2.h"
#include "vector3.h"

#ifndef PHYSICSOBJECT
#define PHYSICSOBJECT

struct{
    vector2_t position;
    vector2_t future_position;
    vector2_t velocity;
    vector2_t acceleration;
    float radius;
    float mass;
    float elasticity;
} typedef physics_object_t;

#endif