#ifdef _WIN32
    #include <windows.h>
#else
    #include <time.h>
#endif

#include <stdlib.h>
#include <stdio.h>

#ifndef FTIMING
#define FTIMING


long get_time_ms();
void sleep_ms(long ms);

#endif