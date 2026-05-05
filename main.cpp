#include <SDL.h>
#include <iostream>

// Window constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Paddle constants
const int PADDLE_WIDTH = 15;
const int PADDLE_HEIGHT = 100;
const int PADDLE1_X = 20;
const int PADDLE2_X = WINDOW_WIDTH - PADDLE_WIDTH - 20; // mirrored from right edge
const float PADDLE_START_Y = 250.0f;
const float PADDLE_SPEED = 300.0f; // pixels per second

// Ball constants
const int BALL_SIZE = 15;
const float BALL_START_X = WINDOW_WIDTH / 2.0f - BALL_SIZE / 2.0f;
const float BALL_START_Y = WINDOW_HEIGHT / 2.0f - BALL_SIZE / 2.0f;
const float BALL_SPEED = 300.0f; // pixels per second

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

    // Paddle state (both start centered vertically)
    float paddle1Y = PADDLE_START_Y;
    float paddle2Y = PADDLE_START_Y;

    // Ball state
    float ballX = BALL_START_X;
    float ballY = BALL_START_Y;
    float ballVelX = BALL_SPEED;  // moving right
    float ballVelY = BALL_SPEED;  // moving down

    // Score state
    int score1 = 0;
    int score2 = 0;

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
        
        // Player 1 controls (W/S)
        if (keyState[SDL_SCANCODE_W]) {
            paddle1Y -= PADDLE_SPEED * deltaTime;
        }
        if (keyState[SDL_SCANCODE_S]) {
            paddle1Y += PADDLE_SPEED * deltaTime;
        }

        // Player 2 controls (Up/Down Arrows)
        if (keyState[SDL_SCANCODE_UP]) {
            paddle2Y -= PADDLE_SPEED * deltaTime;
        }
        if (keyState[SDL_SCANCODE_DOWN]) {
            paddle2Y += PADDLE_SPEED * deltaTime;
        }

        // Clamp both paddles within screen bounds
        if (paddle1Y < 0.0f) paddle1Y = 0.0f;
        if (paddle1Y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle1Y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);
        if (paddle2Y < 0.0f) paddle2Y = 0.0f;
        if (paddle2Y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle2Y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);

        // Update ball position
        ballX += ballVelX * deltaTime;
        ballY += ballVelY * deltaTime;

        // Ball collision with top/bottom walls
        if (ballY < 0.0f) {
            ballY = 0.0f;
            ballVelY = -ballVelY;
        }
        if (ballY + BALL_SIZE > WINDOW_HEIGHT) {
            ballY = static_cast<float>(WINDOW_HEIGHT - BALL_SIZE);
            ballVelY = -ballVelY;
        }

        // Ball collision with left paddle (AABB overlap)
        if (ballX < PADDLE1_X + PADDLE_WIDTH &&
            ballX + BALL_SIZE > PADDLE1_X &&
            ballY + BALL_SIZE > paddle1Y &&
            ballY < paddle1Y + PADDLE_HEIGHT) {
            ballX = static_cast<float>(PADDLE1_X + PADDLE_WIDTH); // snap to right of paddle
            ballVelX = -ballVelX;
        }

        // Ball collision with right paddle (AABB overlap)
        if (ballX + BALL_SIZE > PADDLE2_X &&
            ballX < PADDLE2_X + PADDLE_WIDTH &&
            ballY + BALL_SIZE > paddle2Y &&
            ballY < paddle2Y + PADDLE_HEIGHT) {
            ballX = static_cast<float>(PADDLE2_X - BALL_SIZE); // snap to left of paddle
            ballVelX = -ballVelX;
        }

        // Ball out of bounds (Scoring)
        if (ballX < 0.0f) {
            score2++;
            std::cout << "Player 2 Scores! Score: P1 " << score1 << " - " << score2 << " P2" << std::endl;
            // Reset ball to center
            ballX = BALL_START_X;
            ballY = BALL_START_Y;
            // Serve to the player who scored
            ballVelX = BALL_SPEED; 
        } else if (ballX > WINDOW_WIDTH) {
            score1++;
            std::cout << "Player 1 Scores! Score: P1 " << score1 << " - " << score2 << " P2" << std::endl;
            // Reset ball to center
            ballX = BALL_START_X;
            ballY = BALL_START_Y;
            // Serve to the player who scored
            ballVelX = -BALL_SPEED; 
        }

        // Clear screen with dark background
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw left paddle
        SDL_Rect paddle1Rect = { PADDLE1_X, static_cast<int>(paddle1Y), PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &paddle1Rect);

        // Draw right paddle
        SDL_Rect paddle2Rect = { PADDLE2_X, static_cast<int>(paddle2Y), PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_RenderFillRect(renderer, &paddle2Rect);

        // Draw ball (white square)
        SDL_Rect ball = { static_cast<int>(ballX), static_cast<int>(ballY), BALL_SIZE, BALL_SIZE };
        SDL_RenderFillRect(renderer, &ball);

        SDL_RenderPresent(renderer);
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
