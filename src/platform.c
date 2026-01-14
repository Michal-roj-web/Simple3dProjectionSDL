#include "platform.h"

// SDL variables on the stack

//platform
SDL_Window * window = NULL;
SDL_Renderer * renderer = NULL;
SDL_Event ev;

const int VIDEO_WIDTH = 700;
const int VIDEO_HEIGHT = 700;

// points

int points_n = 20;
vector3 point[20] = {{100,100,400}, {100,0,400} , {100,-100,400}, {0,-100,400}, {-100,-100,400}, {-100,0,400}, {-100,100,400}, {0,100,400} ,
                        {100,100,300}, {100,-100,300}, {-100,-100,300}, {-100,100,300},
                        {100,100,200}, {100,0,200} , {100,-100,200}, {0,-100,200}, {-100,-100,200}, {-100,0,200}, {-100,100,200}, {0,100,200}};
int lines_n = 12;
line lines[12] = {{0,2}, {2,4}, {4,6}, {6,0},
                {0,12}, {2,14}, {4,16}, {6,18},
                {12,14}, {14,16}, {16,18}, {18,12}};

int cube_n = 8;
vector3 cube[8] = {{50, 50, 350}, {50,-50, 350}, {-50,-50,350}, {-50, 50, 350},
                  {50, 50, 250}, {50,-50, 250}, {-50,-50,250}, {-50, 50, 250}};

int lines2_n = 16;
line lines2[16] = {{0,1}, {1,2}, {2,3}, {3,0}, {3,1}, {2,0},
                   {0,4}, {1,5}, {2,6}, {3,7},
                   {4,5}, {5,6}, {6,7}, {7,4}, {5,7}, {6,4}};
// fun functions
int l = 1;
int p = 1;


void Init_scene(int setting)
{
    // clearing the screen
    SDL_Color color = {50, 50, 50, 255};
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.g, color.a);
    SDL_RenderClear(renderer);
    

    // drawing the points
    for(int i = 0; i < cube_n; i++)
    {
        if(p)
        {
            vector2 temp = v3dtov2d(&cube[i]);
            Add_point2d( &temp );
        }   
    }
    for(int i = 0; i < points_n; i++)
    {
        if(p)
        {
            vector2 temp = v3dtov2d(&point[i]);
            Add_point2d( &temp );
        }
    }

    // drawing lines
    for(int i = 0; i < lines_n; i++)
    {
        if(l)
        {
            vector2 a = v3dtov2d(&point[lines[i].a]);
            vector2 b = v3dtov2d(&point[lines[i].b]);

            Add_line2d(&a, &b);
        }
    }
        for(int i = 0; i < lines2_n; i++)
    {
        if(l)
        {
            vector2 a = v3dtov2d(&cube[lines2[i].a]);
            vector2 b = v3dtov2d(&cube[lines2[i].b]);

            Add_line2d(&a, &b);
        }
    }

    // printing render
    SDL_RenderPresent(renderer);
}

void Cycle()
{
    // speed of rotarion
    double ddy = -3.14/600;
    double ddz = 3.14/1200;
    double ddx = -3.14/400;
    // origin point of rotation
    vector3 R_origin = {0,0,300};

    // rotating every vector
    for(int i = 0; i<points_n; i++)
    {
        RotateY(&point[i], &R_origin , ddy);
        RotateZ(&point[i], &R_origin , ddz);
        RotateX(&point[i], &R_origin , ddx);
    }
    ddy = 3.14/500;
    ddz = -3.14/500;
    ddx = -3.14/800;
    for(int i = 0; i<cube_n; i++)
    {
        RotateY(&cube[i], &R_origin , ddy);
        RotateZ(&cube[i], &R_origin , ddz);
        RotateX(&cube[i], &R_origin , ddx);
    }
}




// platform

int start_platform()
{
    srand(time(NULL));

    // start sdl video, events and audio
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
    {
        printf( "SDL could not initialize! SDL Error: %s\n", SDL_GetError() );
        return -2;
    }

    // settings for SDL Window
    SDL_CreateWindowAndRenderer(VIDEO_WIDTH,VIDEO_HEIGHT,0,&window,&renderer);
    SDL_SetWindowTitle(window, "Render3d");


    return 0;
}



void eventsearch()
{
    // update the event
    SDL_PollEvent(&ev);

    // if we are trying to close the program
    if(ev.type == SDL_QUIT)
    {
        stop_platform();
    }
}


void stop_platform()
{
    // stoping all the sdl components
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    window = NULL;
    renderer = NULL;
    SDL_Quit();
    exit(0);
}

//helpers

vector2 v3dtov2d(vector3 * p3)
{
    // setting the field of viev
    float fov = 0.002;

    // temp variables
    float x = (*p3).x, y = (*p3).y, z = (*p3).z;

    // the secret formula x = x/z, y = y/z
    vector2 mp3 = {x /(z*fov), y / (z*fov)};

    mp3.x = (mp3.x + VIDEO_WIDTH/2);
    mp3.y = (mp3.y + VIDEO_HEIGHT/2);

    return mp3;
}

void Add_point2d(vector2 * p2)
{
    // size of the square
    int size = 10;

    // transforming the coordinatest so that {0,0,z} is in the midle of the screen (and in the center of the square)
    float rectx = (*p2).x - size/2;
    float recty = (*p2).y - size/2;

    // making the square
    SDL_Rect rect = {rectx, recty, size, size};

    // drawing the square
    SDL_SetRenderDrawColor(renderer, 200,0,10,255);
    SDL_RenderFillRect(renderer, &rect);
}

void Add_line2d(vector2 * p2_1, vector2 * p2_2)
{
    SDL_SetRenderDrawColor(renderer, 0,200,100,255);
    SDL_RenderDrawLine(renderer, (*p2_1).x, (*p2_1).y, (*p2_2).x, (*p2_2).y);
}

void RotateY(vector3 * p3, vector3 * op, double d)
{
    // making transformed x and z cordinates
    float xt = (*p3).x - (*op).x;
    float zt = (*p3).z - (*op).z;

    // rotating and correcting vectors
    (*p3).x = xt * cos(d) - zt * sin(d);
    (*p3).z = xt * sin(d) + zt * cos(d);

    (*p3).x += (*op).x;
    (*p3).z += (*op).z;
}

void RotateZ(vector3 * p3, vector3 * op, double d)
{
    // making transformed x and z cordinates
    float xt = (*p3).x - (*op).x;
    float yt = (*p3).y - (*op).y;

    // rotating and correcting vectors
    (*p3).x = xt * cos(d) - yt * sin(d);
    (*p3).y = xt * sin(d) + yt * cos(d);

    (*p3).x += (*op).x;
    (*p3).y += (*op).y;
}

void RotateX(vector3 * p3, vector3 * op, double d)
{
    // making transformed x and z cordinates
    float zt = (*p3).z - (*op).z;
    float yt = (*p3).y - (*op).y;

    // rotating and correcting vectors
    (*p3).z = zt * cos(d) - yt * sin(d);
    (*p3).y = zt * sin(d) + yt * cos(d);

    (*p3).z += (*op).z;
    (*p3).y += (*op).y;
}
