#include "simulation.h"

vector2_t new_pos(physics_object_t* obj, float ds){
    vector2_t pos = obj->position;
    vector2_t vel = obj->velocity;

    vector2_t new_pos = {0};
    new_pos.x = pos.x + vel.x * ds;
    new_pos.y = pos.y + vel.y * ds;
}

vector2_t* calculate_new_pos(physics_object_t* objs, float ds, int nobjs){
    size_t bytes = nobjs * sizeof(vector2_t);
    vector2_t* dists = malloc(bytes);
    memset(dists, 0, bytes);

    if(dists == NULL){
        return NULL;
    }

    for(int i = 0; i < nobjs; i++){
        dists[i] = new_pos(&objs[i], ds);
    }
    return dists;
}