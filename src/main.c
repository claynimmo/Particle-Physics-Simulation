#include <stdio.h>
#include <time.h>
#include "physics_object.h"
#include "framerate_timing.h"
#include "vector2.h"
#include "simulation.h"

int main(){
    const int target_framerate = 30;
    const int particle_count = 30;
    const long frame_duration_ms = 1000 / target_framerate;
    printf("Running simulation at %d FPS...\n", target_framerate);

    physics_object_t* objs = malloc(particle_count * sizeof(physics_object_t));
    if (objs == NULL) {
        printf("Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // main loop. Runs for a bounded amount of frames, so it can exit cleanly
    long last_time = get_time_ms();
    for(int frame = 0; frame < 300; frame++){

        long now = get_time_ms();
        long delta_ms = now - last_time;
        float delta = delta_ms / 1000.0f;
        last_time = now;

        adjust_values(objs, delta, particle_count);
        // handle collisions
        for(int i = 0; i < particle_count; i++){
            physics_object_t a = objs[i];
            for(int j = 0; j < particle_count; j++){
                if(i == j){continue;}
                physics_object_t b = objs[j];
                if(check_bounds(&a, &b)){
                    resolve_collision(&a, &b);
                }
            }
        }
        apply_values(objs, particle_count);

        // rendering
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        for(int i = 0; i < particle_count; i++){
            draw_circle(renderer,
                        objs[i].position.x,
                        objs[i].position.y,
                        objs[i].radius);
        }

        SDL_RenderPresent(renderer);
        if(delta_ms < frame_duration_ms){
            sleep_ms(frame_duration_ms - delta_ms);
        }
    }

    free(objs);
    return EXIT_SUCCESS;
}