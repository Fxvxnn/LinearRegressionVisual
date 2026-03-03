#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "linearRegression.h"
#include "geometry.h"
#include <iostream>

#include <vector>

constexpr const char* TITLE = "LinearRegression";
constexpr int WIDTH = 1920;
constexpr int HEIGHT = 1080;

static SDL_Window *window = nullptr;
static SDL_Renderer *renderer = nullptr;
static LinearRegression linearRegression;


SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer(TITLE, WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create Window/Renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    linearRegression = LinearRegression(0, 0, WIDTH, HEIGHT);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {

    Point p = Point(0, 0);
    switch (event->type)
    {
    case SDL_EVENT_QUIT:
        return SDL_APP_SUCCESS; 
        break;

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        p = Point(event->motion.x, event->motion.y);
        linearRegression.addPoint(p);
    
    case SDL_EVENT_KEY_DOWN:
        if (event->key.key == SDLK_RIGHT) {
            linearRegression.update();
        }
        
        break;
    
    default:
        break;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    linearRegression.draw(renderer);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {

}
