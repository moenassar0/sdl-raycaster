#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <math.h>
#include <stdbool.h>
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

static double cast_ray(const Player *p, double ray_x, double ray_y){
    const double step = 0.02;
    for(int sample = 1;; ++sample){
        double total_step = (sample * step);
        int compare_x = (int) floor(p->x + total_step * ray_x);
        int compare_y = (int) floor(p->y + total_step * ray_y);

        if(wall_at(compare_x, compare_y)){
            return total_step;
        }
    }
}

static void draw_slice(SDL_Renderer *r, int column, double depth){
    // Since our camera projection is 2 units wide, every unit in our world is the world's width divided by 2 pixels large.
    // We can also use our height to calculate this but we need to find our project's height first using ((2 * HEIGHT) / WIDTH)
    // double pixels_per_unit = WIDTH / 2.0;
    double fov = FOV * M_PI / 180;
    double pixels_per_unit = WIDTH / (2.0 * tan(fov / 2.0));

    depth = fmax(depth, 0.001);
    double projected_wall_height = 1.0 / depth;

    double height_in_pixels = projected_wall_height * pixels_per_unit;

    // Limit height to the screen
    int pixels = (int) fmin(height_in_pixels, HEIGHT);

    // Center the stripe vertically
    int top = (HEIGHT - pixels) / 2;
    int bottom = top + pixels - 1;

    SDL_SetRenderDrawColor(r, 200, 150, 100, 255);
    SDL_RenderDrawLine(r, column, top, column, bottom);
}

static void draw_walls(SDL_Renderer *r, const Player *p){
    double forward_x = cos(p->angle);
    double forward_y = sin(p->angle);

    double depth = cast_ray(p, forward_x, forward_y);
    draw_slice(r, WIDTH / 2, depth);
}

static void draw_background(SDL_Renderer *r){
    SDL_SetRenderDrawColor(r, 60, 82, 104, 255);
    SDL_RenderClear(r);
    SDL_Rect floor_rect = {0, HEIGHT / 2, WIDTH, HEIGHT / 2};
    SDL_SetRenderDrawColor(r, 52, 47, 44, 255);
    SDL_RenderFillRect(r, &floor_rect);
}

int main(void){
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Raycaster", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *r = SDL_CreateRenderer(window, -1, 0);
    if (!r) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Event event;

    Player player = {2.5, 3.5, 0.0};

    Uint32 previous = SDL_GetTicks();

    bool app_running = true;

    while (app_running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app_running = false;
            }
        }
        
        if (!app_running) break;

        Uint32 now = SDL_GetTicks();
        double elapsed = (now - previous) / 1000.0;
        double dt = fmin(elapsed, 0.05);
        previous = now;

        draw_background(r);
        draw_walls(r, &player);
        SDL_RenderPresent(r);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
