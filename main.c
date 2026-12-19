#include <SDL2/SDL.h>
#include <stdio.h>

int FOV = 90;

enum { WIDTH = 800, HEIGHT = 600 };

typedef struct {
    double x, y;
    double angle;
} Player;

enum { MAP_W = 8, MAP_H = 7 };

static const char world[MAP_H][MAP_W + 1] = {
    "########",
    "#......#",
    "#...#..#",
    "#.....##",
    "#..#...#",
    "#......#",
    "########"
};

static bool wall_at(int x, int y){
    if (x < 0 || x >= MAP_W || y < 0 || y >= MAP_H){
        return true;
    }

    return world[y][x] == '#';
}

int main(int argc, char *argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *pwindow = SDL_CreateWindow("Hello world!", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    
    if (pwindow == NULL) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Delay(3000);

    SDL_DestroyWindow(pwindow);
    SDL_Quit();
    return 0;
}
