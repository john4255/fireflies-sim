#include <SDL.h>
#include <iostream>
#include "firefly.h"

using namespace std;

int main(int argc, char* args[]) {
    // Initialize SDL2
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Create a window
    SDL_Window* window = SDL_CreateWindow(
        "SDL2 Example Window",        // Window title
        SDL_WINDOWPOS_CENTERED,       // Initial x position
        SDL_WINDOWPOS_CENTERED,       // Initial y position
        680,                          // Width, in pixels
        680,                          // Height, in pixels
        SDL_WINDOW_SHOWN              // Flags
    );

    if (window == nullptr) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // Create a renderer for the window
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    FireFly ff;

    // Declare rect of square
    SDL_Rect squareRect;

    // Square dimensions: Half of the min(SCREEN_WIDTH, SCREEN_HEIGHT)
    squareRect.w = 40;
    squareRect.h = 30;

    // Square position: In the middle of the screen
    squareRect.x = 10;
    squareRect.y = 10;

    // Event loop
    bool quit = false;
    SDL_Event e;
    while (!quit) {
        // Handle events on queue
        while (SDL_PollEvent(&e) != 0) {
            // User requests quit
            if (e.type == SDL_QUIT) {
                quit = true;
            }
            // User presses a key
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_ESCAPE) { // Pressing 'Escape' quits
                    quit = true;
                }
            }
        }

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00); // White background
        SDL_RenderClear(renderer);

        // // Initialize renderer color white for the background
        // SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);

        // // Clear screen
        // SDL_RenderClear(renderer);

        // Set renderer color red to draw the square
        
        if (ff.checkIsOn()) {
            // cout << "on" << endl;
            SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            // cout << "off" << endl;
            // SDL_SetRenderDrawColor(renderer, 0x00, 0xFF, 0x00, 0xFF);
        }
        ff.update();
        SDL_RenderFillRect(renderer, &squareRect);

        // Update screen
        SDL_RenderPresent(renderer);

        SDL_Delay(50);
        // squareRect.x += 1;
    }

    // Clean up resources
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}