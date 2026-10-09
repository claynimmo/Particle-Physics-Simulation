#include <stdio.h>
#include <time.h>
#include "physics_object.h"
#include "framerate_timing.h"
#include "vector2.h"

int main(){
    const int target_framerate = 30;
    const int particle_count = 30;
    const long frame_duration_ms = 1000 / target_framerate;
    printf("Running simulation at %d FPS...\n", target_framerate);

    long last_time = get_time_ms();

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

        printf("Frame %d, delta = %ld ms\n", frame, delta_ms);

        if(delta_ms < frame_duration_ms){
            sleep_ms(frame_duration_ms - delta_ms);
        }
    }

    free(objs);
    return EXIT_SUCCESS;
}