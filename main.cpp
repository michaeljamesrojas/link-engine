#include <SDL.h>
#include <iostream>

// Window constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Paddle constants
const int PADDLE_WIDTH = 15;
const int PADDLE_HEIGHT = 100;
const int PADDLE_X = 20;
const float PADDLE_START_Y = 250.0f;
const float PADDLE_SPEED = 300.0f; // pixels per second

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }
    
    SDL_Window* window = SDL_CreateWindow("Pong", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    if (window == nullptr) {
        std::cout << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cout << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    std::cout << "SDL Initialized Successfully!" << std::endl;
    std::cout << "Window Created Successfully!" << std::endl;
    std::cout << "Renderer Created Successfully!" << std::endl;

    // Paddle state
    float paddleY = PADDLE_START_Y;

    // Delta time tracking
    Uint32 lastTick = SDL_GetTicks();

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        // Calculate delta time
        Uint32 currentTick = SDL_GetTicks();
        float deltaTime = (currentTick - lastTick) / 1000.0f; // convert ms to seconds
        lastTick = currentTick;

        // Read keyboard state
        const Uint8* keyState = SDL_GetKeyboardState(NULL);
        if (keyState[SDL_SCANCODE_W]) paddleY -= PADDLE_SPEED * deltaTime;
        if (keyState[SDL_SCANCODE_S]) paddleY += PADDLE_SPEED * deltaTime;

        // Clamp paddle within screen bounds
        if (paddleY < 0.0f) paddleY = 0.0f;
        if (paddleY > WINDOW_HEIGHT - PADDLE_HEIGHT) paddleY = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);

        // Clear screen with dark background
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw paddle (white rectangle on the left side)
        SDL_Rect paddle = { PADDLE_X, static_cast<int>(paddleY), PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &paddle);

        SDL_RenderPresent(renderer);
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
