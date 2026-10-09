#include "framerate_timing.h"

long get_time_ms() {
    #ifdef _WIN32
        return GetTickCount(); // Returns milliseconds since system start
    #else
        struct timespec ts;
        if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
            perror("clock_gettime failed");
            exit(EXIT_FAILURE);
        }
        return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    #endif
}

void sleep_ms(long ms) {
    #ifdef _WIN32
        Sleep((DWORD)ms); // Sleep in milliseconds
    #else
        struct timespec ts;
        ts.tv_sec = ms / 1000;
        ts.tv_nsec = (ms % 1000) * 1000000;
        nanosleep(&ts, NULL);
    #endif
}