#include "simulation.h"
#include "vector.h"
#include "bounds2.h"
#include <math.h>


// adjusts the velocity using the acceleration, and calculates the predicted next position
void adjust_values(physics_object_t* objs, float dt, int nobjs){
    for(int i = 0; i < nobjs; i++){
        physics_object_t* o = &objs[i];

        vector2_t da = vec2_mul(&o->acceleration, dt);
        vector2_t dv = vec2_mul(&o->velocity, dt);
        o->velocity = vec2_add(&o->velocity, &da);

        // Predict new position
        o->future_position = vec2_add(&o->position, &dv);
    }
}

void apply_values(physics_object_t* objs, int nobjs){
    for(int i = 0; i < nobjs; i++){
        physics_object_t* o = &objs[i];
        o->position = o->future_position;
    }
}

void resolve_collision(physics_object_t* a, physics_object_t* b){
    vector2_t n = vec2_sub(&b->future_position, &a->future_position);
    float dist = vec2_mag(&n);
    if(dist == 0.0f) return; // avoid division by zero
    float radius_sum = a->radius + b->radius;
    
    // normalize
    n = vec2_mul(&n, 1.0f / dist);

    // penetration correction to remove the overlap
    float penetration = radius_sum - dist;
    if(penetration > 0.0f){
        float total_mass = a->mass + b->mass;
        vector2_t p1 = vec2_mul(&n, penetration * (b->mass / total_mass));
        vector2_t p2 = vec2_mul(&n, penetration * (a->mass / total_mass));
        a->future_position = vec2_sub(&a->future_position, &p1);
        b->future_position = vec2_add(&b->future_position, &p2);
    }

    // relative velocity
    vector2_t rv = vec2_sub(&b->velocity, &a->velocity);

    float vel_along_normal = vec2_dot(&rv, &n);
    if(vel_along_normal > 0.0f) return; // moving apart

    float e = fmaxf(a->elasticity, b->elasticity);

    float j = -(1 + e) * vel_along_normal;
    j /= (1.0f / a->mass) + (1.0f / b->mass);

    vector2_t impulse = vec2_mul(&n, j);
    vector2_t i1 = vec2_mul(&impulse, 1.0f / a->mass);
    vector2_t i2 = vec2_mul(&impulse, 1.0f / b->mass);
    a->velocity = vec2_sub(&a->velocity, &i1);
    b->velocity = vec2_add(&b->velocity, &i2);
}

void handle_border_collision(physics_object_t* o, int screen_w, int screen_h){
    float r = o->radius;
    float e = o->elasticity;
    if(o->future_position.x - r < 0){
        o->future_position.x = r;
        o->velocity.x = -o->velocity.x * e;
    }
    if(o->future_position.x + r > screen_w){
        o->future_position.x = screen_w - r;
        o->velocity.x = -o->velocity.x * e;
    }
    if(o->future_position.y - r < 0){
        o->future_position.y = r;
        o->velocity.y = -o->velocity.y * e;
    }
    if(o->future_position.y + r > screen_h){
        o->future_position.y = screen_h - r;
        o->velocity.y = -o->velocity.y * e;
    }
}


bounds2_t calculate_bounds(vector2_t* pos, float rad){
    bounds2_t b = {0};
    b.min.x = pos->x - rad;
    b.min.y = pos->y - rad;
    b.max.x = pos->x + rad;
    b.max.y = pos->y + rad;
    return b;
}

int check_bounds(physics_object_t *a, physics_object_t *b){
    vector2_t p1 = a->future_position;
    vector2_t p2 = b->future_position;
    bounds2_t p1_bounds = calculate_bounds(&p1, a->radius);
    bounds2_t p2_bounds = calculate_bounds(&p2, b->radius);
    return (p1_bounds.max.x >= p2_bounds.min.x) && (p1_bounds.min.x <= p2_bounds.max.x) &&
           (p1_bounds.max.y >= p2_bounds.min.y) && (p1_bounds.min.y <= p2_bounds.max.y);
}