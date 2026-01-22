#ifndef PLATFORM_H
#define PLATFORM_H

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct
{
    float x,y;
}vector2;

typedef struct
{
    float x,y,z;
}vector3;

typedef struct
{
    int a,b;
}line;


// basics
int start_platform();
void stop_platform();
void eventsearch();

// fun functions
void Init_scene(int setting);
void Cycle();

// helpers
void Add_point2d(vector2 * p2);
void Add_line2d(vector2 * p2_1, vector2 * p2_2);
vector2 v3dtov2d(vector3 * p3);
void RotateY(vector3 * p3, vector3 * op, double d);
void RotateZ(vector3 * p3, vector3 * op, double d);
void RotateX(vector3 * p3, vector3 * op, double d);

#endif