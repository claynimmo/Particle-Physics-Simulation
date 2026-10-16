#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include "display.h"
#include "physics_object.h"
#include "framerate_timing.h"
#include "vector2.h"
#include "simulation.h"


static float frand(float min, float max){
    return min + (max - min) * ((float)rand() / (float)RAND_MAX);
}

int main(){
    srand((unsigned)time(NULL));
    const int particle_count = 50;

    physics_object_t* objs = malloc(particle_count * sizeof(physics_object_t));
    for(int i = 0; i < particle_count; i++){
        objs[i].radius = frand(8,18);

        // Initialize all variables of the particle randomly, to give variation in the starting state to make the simulation more interesting
        objs[i].position.x = frand(50, 750);
        objs[i].position.y = frand(50, 550);

        objs[i].velocity.x = frand(-300.0f, 300.0f);
        objs[i].velocity.y = frand(-300.0f, 300.0f);

        objs[i].mass = objs[i].radius / 5;
        objs[i].elasticity = frand(0.2f, 1.0f);
        objs[i].acceleration.x = 0.0f;
        objs[i].acceleration.y = 9.0f;
    }
    if (objs == NULL) {
        printf("Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    open_window();


    long last_time = get_time_ms();
    bool running = true;
    while(running){
        running = should_quit();
        long now = get_time_ms();
        long delta_ms = now - last_time;
        float delta = delta_ms / 1000.0f;
        last_time = now;

        adjust_values(objs, delta, particle_count);

        for(int i = 0; i < particle_count; i++){
            int win_w = 800, win_h = 600;
            get_window_size(&win_w, &win_h);
            handle_border_collision(&objs[i], win_w, win_h);
        }
        for(int i = 0; i < particle_count; i++){
            physics_object_t* a = &objs[i];
            for(int j = 0; j < particle_count; j++){
                if(i == j){continue;}
                physics_object_t* b = &objs[j];
                if(check_bounds(a, b)){
                    resolve_collision(a, b);
                }
            }
        }
        apply_values(objs, particle_count);
        reset_display();

        for (int i = 0; i < particle_count; i++) {
            int r = (int)objs[i].radius;
            if (r > MAX_RADIUS) r = MAX_RADIUS;
            render_particle(objs[i].position.x, objs[i].position.y, r);
        }

        update_display();
    }

    close_window();

    free(objs);
    return EXIT_SUCCESS;
}