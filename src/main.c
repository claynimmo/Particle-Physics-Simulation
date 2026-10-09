#include <stdio.h>
#include <SDL3/SDL.h>
#include <time.h>
#include "physics_object.h"
#include "framerate_timing.h"
#include "vector2.h"
#include "simulation.h"
void draw_circle(SDL_Renderer* r, int cx, int cy, int radius){
    for(int x = -radius; x <= radius; x++){
        for(int y = -radius; y <= radius; y++){
            if(x*x + y*y <= radius*radius){
                SDL_RenderPoint(r, cx + x, cy + y);
            }
        }
    }
}
static float frand(float min, float max){
    return min + (max - min) * ((float)rand() / (float)RAND_MAX);
}

int main(){
    srand((unsigned)time(NULL));
    const int target_framerate = 30;
    const int particle_count = 50;
    printf("Running simulation at %d FPS...\n", target_framerate);

    physics_object_t* objs = malloc(particle_count * sizeof(physics_object_t));
    for(int i = 0; i < particle_count; i++){
        objs[i].radius = frand(13,18);

        // Random position inside the window
        objs[i].position.x = frand(50, 750);
        objs[i].position.y = frand(50, 550);

        objs[i].velocity.x = frand(-300.0f, 300.0f);
        objs[i].velocity.y = frand(-300.0f, 300.0f);

        objs[i].mass = 1.0f;
        objs[i].elasticity = frand(0.2f, 1.0f);
        objs[i].acceleration.x = 0.0f;
        objs[i].acceleration.y = 90.0f;
    }
    objs[0].radius = 5;
    objs[0].position.x = 10;
    objs[0].position.y = 20;
    objs[0].velocity.x = 10;
    if (objs == NULL) {
        printf("Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    if(!SDL_Init(SDL_INIT_VIDEO)){
        printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Physics",
        800, 600,
        SDL_WINDOW_RESIZABLE
    );

    if(!window){
        printf("SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if(!renderer){
        printf("SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    
    // main loop. Runs for a bounded amount of frames, so it can exit cleanly
    long last_time = get_time_ms();
    bool running = true;
    while(running){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT){
                running = false;
            }
        }
        long now = get_time_ms();
        long delta_ms = now - last_time;
        float delta = delta_ms / 1000.0f;
        last_time = now;

        adjust_values(objs, delta, particle_count);
        // handle collisions
        for(int i = 0; i < particle_count; i++){
            int win_w = 800, win_h = 600;
            SDL_GetWindowSize(window, &win_w, &win_h);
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
        SDL_Delay(1000 / target_framerate);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    free(objs);
    return EXIT_SUCCESS;
}