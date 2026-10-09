#include <stdint.h>
#include "vector2.h"
#include "vector3.h"

#ifndef PHYSICSOBJECT
#define PHYSICSOBJECT

struct{
    vector2_t pos;
    vector2_t velocity;
} typedef physics_object_t;

#endif