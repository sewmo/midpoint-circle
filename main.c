#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
    
const int WIN_WIDTH = 800;
const int WIN_HEIGHT = 800;

typedef struct {
    int cx;
    int cy;
    int radius;
    int thickness;
    bool filled;
} Circle;

void pollInput(SDL_Event* event, bool* shouldQuit);
void drawCircle(SDL_Renderer* renderer, Circle* circle);
void fillRow(SDL_Renderer* renderer, int x1, int x2, int y);

int main(int argc, char** argv) {  

    if (SDL_Init(SDL_INIT_VIDEO) != 0) { printf("ERROR: SDL_Init Error: %s\n", SDL_GetError()); return 1; }
    SDL_Window* window = SDL_CreateWindow("Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_WIDTH, WIN_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) { printf("ERROR: SDL_CreateWindow Error: %s\n", SDL_GetError()); SDL_Quit(); return 1; }
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) { printf("ERROR: SDL_CreateRenderer Error: %s\n", SDL_GetError()); SDL_Quit(); return 1; }

    SDL_Event event;

    bool shouldQuit = false;

    Circle myCircle = (Circle){.cx = WIN_WIDTH / 2, .cy = WIN_HEIGHT / 2, .radius = 150, .thickness = 1, .filled = true};

    printf("DEBUG: Starting program...\n");

    while (!shouldQuit) {

        pollInput(&event, &shouldQuit);

        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0xFF, 0x00, 0x00, 0xFF);
        
        drawCircle(renderer, &myCircle);

        SDL_RenderPresent(renderer);

    }

    printf("DEBUG: Exiting program...\n");

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();

    return 0;
}

void drawCircle(SDL_Renderer* renderer, Circle* circle) {
    int x = 0;
    int y = -circle->radius;
    int t = circle->thickness;
    bool f = circle->filled;

    while (x < -y) {
        float yMid = y + 0.5;

        if (x*x + yMid * yMid > circle->radius * circle->radius) {
            y += 1;
        }
        
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx + x, circle->cy + y, t, t});
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx - x, circle->cy + y, t, t});        
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx + x, circle->cy - y, t, t});
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx - x, circle->cy - y, t, t});
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx + y, circle->cy + x, t, t});
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx + y, circle->cy - x, t, t});
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx - y, circle->cy + x, t, t});
        SDL_RenderFillRect(renderer, &(SDL_Rect){circle->cx - y, circle->cy - x, t, t});

        if (f) {
            fillRow(renderer, circle->cx - x, circle->cx + x, circle->cy + y);
            fillRow(renderer, circle->cx - x, circle->cx + x, circle->cy - y);

            fillRow(renderer, circle->cx + y, circle->cx - y, circle->cy + x);
            fillRow(renderer, circle->cx + y, circle->cx - y, circle->cy - x);
        }

        x += 1;
    }
}

void fillRow(SDL_Renderer* renderer, int x1, int x2, int y) {
    SDL_RenderDrawLine(renderer, x1, y, x2, y);
}

void pollInput(SDL_Event* event, bool* shouldQuit) {
    while (SDL_PollEvent(event)) {
        switch ((*event).type) {
            case SDL_QUIT: {
                *shouldQuit = true;
                break;
            }
            case SDL_KEYDOWN: {
                switch ((*event).key.keysym.sym) {
                    case SDLK_q: {
                        *shouldQuit = true;
                        break;
                    }
                    default: {
                        break;
                    }
                }
                break;
            }
            case SDL_KEYUP: {
                break;
            }
            default: {
                break;
            }
        }
    }
}