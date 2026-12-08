#include <stdint.h>
#include "vector2.h"
#include "vector3.h"
#ifndef VECTORMATH
#define VECTORMATH

// vector math functions
// dot product gives a value of how much vector A lies along vector B
// cross product gives the direction perpendicular to A and B

vector2_t vec2_add(const vector2_t* a, const vector2_t* b);
vector2_t vec2_sub(const vector2_t* a, const vector2_t* b);
vector2_t vec2_mul(const vector2_t* a, float b);
float     vec2_mag(const vector2_t* a);
float     vec2_cross(const vector2_t* a, const vector2_t* b);
float     vec2_dot(const vector2_t* a, const vector2_t* b);
vector2_t vec2_norm(const vector2_t* a);

vector3_t vec3_add(const vector3_t* a, const vector3_t* b);
vector3_t vec3_sub(const vector3_t* a, const vector3_t* b);
vector3_t vec3_mul(const vector3_t* a, float b);
float     vec3_mag(const vector3_t* a);
vector3_t vec3_cross(const vector3_t* a, const vector3_t* b);
float     vec3_dot(const vector3_t* a, const vector3_t* b);
vector3_t vec3_norm(const vector3_t* a);

#endif