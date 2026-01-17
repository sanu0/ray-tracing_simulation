#include <stdio.h>
#include<SDL2/SDL.h>
#include<math.h>

#define WIDTH 900
#define HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_BLACK 0x00000000


struct Circle
{
    double x;
    double y;
    double r;
};

void FillCircle(SDL_Surface* surface, struct Circle circle, Uint32 color)
{
    double radius_squared = pow(circle.r,2);

    for(double x=circle.x-circle.r; x<= circle.x+circle.r;x++){
        for(double y=circle.y-circle.r; y<= circle.y+circle.r; y++){
            double distance_squared = pow(x-circle.x,2) + pow(y-circle.y,2);
            if(distance_squared < radius_squared){
                SDL_Rect pixel = (SDL_Rect){x,y,1,1};
                SDL_FillRect(surface,&pixel,color);
            }
        }
    }
}

int main(){
	
    /* This code create a new window in C.*/
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Raytracing", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    
    /**This code snippet below is about rendering a rectangle on the screen with 200,200,200,200 dimension. Using tis rectangle we can 
    also render circle like many small rectangles in circular shape and all.*/

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    /**
    SDL_Rect rect = (SDL_Rect){200,200,200,200};
    SDL_FillRect(surface, &rect, COLOR_WHITE);
    
    The basic code snippet to render a rectangle on the screen.
    */

    struct Circle circle = {200,200,80};
    SDL_Rect erase_rect = (SDL_Rect){0,0,WIDTH,HEIGHT};
    int simulation_running = 1;
    SDL_Event event;
    while(simulation_running){
        
        //quitting-event-loop
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT){
                simulation_running = 0;
             }
             if(event.type == SDL_MOUSEMOTION && event.motion.state != 0)
             {
                circle.x = event.motion.x;
                circle.y = event.motion.y;
             }
        }
        
        SDL_FillRect(surface , &erase_rect,COLOR_BLACK);
        FillCircle(surface,circle,COLOR_WHITE);
        SDL_UpdateWindowSurface(window);
        SDL_Delay(10);
    }
}
