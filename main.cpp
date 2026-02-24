#include <SDL.h>
#include <iostream>
#include <cstdlib>

#include "firefly.h"

using namespace std;

const int N_ROWS = 34;
const int N_COLS = 34;

int getNeighbor(int x){
    int delta = 2 * (rand() % 2) - 1;
    int y = x + delta;
    if (y < 0) {
        y += N_ROWS;
    }
    y = y % N_ROWS;
    return y;
}

int getSafeNeighbor(int x) {
    x = x % N_ROWS;
    if (x < 0) {
        x += N_ROWS;
    }
    return x;
}

void printVariance(double values[], int n, bool init) {
    double mean = 0.0;
    for(int i=0; i<n; i++) {
        mean += values[i] / n;
    }
    if (init) {
        cout<<"mean0="<<mean<<endl;
    } else {
        cout<<"mean="<<mean<<endl;
    }
    double var = 0.0;
    for(int i=0; i<n; i++) {
        var += (values[i] - mean) * (values[i] - mean) / n;
    }
    if (init) {
        cout << "var0=" << var << endl;
    } else {
        cout << "var=" << var << endl;
    }
}

int main(int argc, char* args[]) {
    srand(time(0));

    // Initialize SDL2
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Create a window
    SDL_Window* window = SDL_CreateWindow(
        "Fireflies Simulation",        // Window title
        SDL_WINDOWPOS_CENTERED,       // Initial x position
        SDL_WINDOWPOS_CENTERED,       // Initial y position
        N_ROWS * 20,                          // Width, in pixels
        N_COLS * 20,                          // Height, in pixels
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

    FireFly fireflies[N_ROWS][N_COLS];
    double thetaDotsInit[N_ROWS * N_COLS];
    for (int i=0; i < N_ROWS; i++) {
        for(int j=0; j < N_COLS; j++) {
            thetaDotsInit[i*N_COLS + j] = fireflies[i][j].getThetaDot();
        }
    }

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
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00); // Black background
        SDL_RenderClear(renderer);

        // Set renderer color red to draw the square
        
        double thetaDots[N_ROWS * N_COLS];
        for (int i=0; i < N_ROWS; i++) {
            for(int j=0; j < N_COLS; j++) {
                SDL_Rect squareRect;
                squareRect.x = 20 * i + 5;
                squareRect.y = 20 * j + 5;
                squareRect.w = 10;
                squareRect.h = 10;
                
                if (fireflies[i][j].checkIsOn()) {
                    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
                    SDL_RenderFillRect(renderer, &squareRect);

                    int r = rand() % 5000;
                    if(r == 0) {
                        for(int x = -10; x < 11; x++) {
                            for(int y=-10; y < 11; y++) {
                                if (x == i && y == j) {
                                    continue;
                                }
                                fireflies[getSafeNeighbor(i+x)][getSafeNeighbor(j+y)].notify(fireflies[i][j].getThetaDot());
                            }
                        }
                    }
                }
                fireflies[i][j].update();
                thetaDots[i*N_COLS + j] = fireflies[i][j].getThetaDot();
            }
        }

        printVariance(thetaDotsInit, N_ROWS*N_COLS, true);
        printVariance(thetaDots, N_ROWS*N_COLS, false);

        // Update screen
        SDL_RenderPresent(renderer);

        SDL_Delay(5);
        // squareRect.x += 1;
    }

    // Clean up resources
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}