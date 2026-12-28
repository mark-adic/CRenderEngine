#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 600
#define DEFAULT_SIDE_LENGTH 200.0f
#define PI 3.1415926f

#define TXT_COLOUR {255,255,255,255}
#define DEFAULT_DISTANCE DEFAULT_SIDE_LENGTH
#define DEFAULT_PERSPECTIVE_STRENGTH 0.001f
#define DEFAULT_HALF_ANGLE 1.0f/3.0f*PI

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

#include "Utils3d.c" /* has access to everything above */
#include "Camera.c"

static Camera *camera= NULL;

Camera *init_camera(Point3d apex, Point3d axis, Point3d up, float fov){
    Ray ray= {apex, axis};
    Camera *cam= malloc(sizeof(Camera));
    *cam= (Camera) {
        .ray=ray,
        .half_angle= fov,
        .up= up
    };
    printf("%f",cam->half_angle);
    return cam;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetRenderVSync(renderer, 1);
    camera= init_camera(
        (Point3d) {0.0f, 0.0f, -500.0f},
        (Point3d) Z_AXIS,
        (Point3d) Y_AXIS,
        DEFAULT_HALF_ANGLE
    );

    //SDL_SetAppMetadata("Example Renderer Points", "1.0", "com.example.renderer-points");
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!SDL_CreateWindowAndRenderer("rotating:cube", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    switch (event->type) {
    case SDL_EVENT_QUIT:
        printf("%f", camera->half_angle);
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

static long count_frames=0l;
Point2d get_window_dimensions(){
    return (Point2d) {WINDOW_WIDTH, WINDOW_HEIGHT};
}
void draw_point(Point3d p3d, Camera camera){
    
    if(!is_seen(p3d, camera)){
        return;
    }
    
    Point2d window_dim= get_window_dimensions();
    Point2d p2d= xy_proj(p3d, camera);
    p2d= center_origin(p2d, window_dim);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderPoint(renderer, p2d.x, p2d.y);
}
void draw_line(Point3d p1, Point3d p2, Camera camera){
    
    if(!is_seen(p1, camera) && !is_seen(p2, camera)){
        return;
    }
    
    Point2d window_dim= get_window_dimensions();
    Point2d p2d1= center_origin(xy_proj(p1, camera), window_dim);
    Point2d p2d2= center_origin(xy_proj(p2, camera), window_dim);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderLine(renderer, p2d1.x, p2d1.y, p2d2.x, p2d2.y);
}

void draw_cube(Cube cube, Camera camera){
    Point3d *vertices= get_cube_vertices(cube);

    for(int i=0; i< VTX_CUBE; i++){
        draw_point(vertices[i], camera);
        draw_line(vertices[i], vertices[(i+1) % VTX_CUBE], camera);
    }
    
    free(vertices);
}
void render_objects(Uint64 dt, Camera camera){
    if(count_frames> 1000000){
        count_frames=0;
    }
    count_frames++;
    
    Cube cube={
        .centre= get_origin_3d(),
        .rotation= {0, 1, 0},
        .side_length= 50.0f,
        .angle= 0.001*count_frames
    };
    
    
    draw_cube(cube, camera);

    
    for(int i=0; i<50; i++){
        for(int j=0; j<50; j++){
            for(int k=0; k<50; k++){
                Point3d p= {100*i-WINDOW_WIDTH/2, 100*j-WINDOW_HEIGHT/2, 100*k};
                if(is_seen(p, camera)){
                    draw_point(p, camera);
                }
                
            }
        }
    }
    
}
Uint64 show_fps(Uint64 time_of_last_frame, Uint64 time_of_this_frame){

    Uint64 frame_time_ms= -(time_of_this_frame - time_of_last_frame);
    
    //printf("/%f/", frames_per_second);
    char buffer[40];
    sprintf(buffer, "frame time: %ld ms", frame_time_ms);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderDebugText(renderer, 0, 0, buffer);
    return frame_time_ms;
}
void set_backround_colour(int r, int g, int b, int alpha){
    SDL_SetRenderDrawColor(renderer, r, g, b, alpha);
}

Uint64 t_last, frame_time;
SDL_AppResult SDL_AppIterate(void *appstate) // main loop
{
    
    //AppState *state = (AppState *)appstate;
    t_last=SDL_GetTicks();
    SDL_RenderClear(renderer);
    
    render_objects(frame_time, *camera); 
    
    const bool *keys = SDL_GetKeyboardState(NULL);
    Point3d sum_camera_moves= get_origin_3d();

    if (keys[SDL_SCANCODE_W])
        sum_camera_moves= vector_sum(sum_camera_moves, camera_forward(*camera));
    if (keys[SDL_SCANCODE_S])
        sum_camera_moves= vector_sum(sum_camera_moves, camera_back(*camera));
    if (keys[SDL_SCANCODE_A])
        sum_camera_moves= vector_sum(sum_camera_moves, camera_left(*camera));
    if (keys[SDL_SCANCODE_D])
        sum_camera_moves= vector_sum(sum_camera_moves, camera_right(*camera));
    if(keys[SDL_SCANCODE_LSHIFT])
        sum_camera_moves= vector_sum(sum_camera_moves, camera_down(*camera));
    if(keys[SDL_SCANCODE_SPACE])
        sum_camera_moves= vector_sum(sum_camera_moves, camera_up(*camera));
    if(keys[SDL_SCANCODE_UP])
        *camera= rotate_camera(camera_right(*camera), *camera);
    if(keys[SDL_SCANCODE_DOWN])
        *camera= rotate_camera(camera_left(*camera), *camera);
    if(keys[SDL_SCANCODE_LEFT])
        *camera= rotate_camera(camera_up(*camera), *camera);
    if(keys[SDL_SCANCODE_RIGHT])
        *camera= rotate_camera(camera_down(*camera), *camera);
    if(keys[SDL_SCANCODE_1])
        *camera= change_camera_fov(-0.01*PI, *camera);
    if(keys[SDL_SCANCODE_2])
        *camera= change_camera_fov(0.004*PI, *camera);
    if(keys[SDL_SCANCODE_P])
        display_camera(*camera);

    *camera= move_camera(scalar_product(frame_time, sum_camera_moves), *camera);
    //SDL_Log("Camera position: (%.2f, %.2f, %.2f)",
    //        *camera.ray.x, *camera.ray.y, *camera.ray.z);

    SDL_Delay(fmax(0.0f, 12.0f-frame_time));
   
    frame_time=show_fps(SDL_GetTicks(), t_last);
    set_backround_colour(25, 25, 25, SDL_ALPHA_OPAQUE);
    SDL_RenderPresent(renderer);

    
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result){
    SDL_free(appstate);
    SDL_Quit();
}
