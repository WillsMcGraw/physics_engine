// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Header Files
#include "vector.h"
#include "raylib.h"

// Constants
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 400

// Global Variables
vector ball1;
vector ball2;
float ball_acc = 10.0f; // 10 Pixels per second per second
float friction_acc = 3; // 3 Pixels per second per second
float ball_radius = 30; // 30 Pixel radius
float wall_bounce_factor = -0.95;
float ball_mass = 1;

// Declarations
static void update();
static void draw();
static void check_keys(vector *ball);
static void check_positioning(vector *ball);
static bool check_collision(vector ball_1, vector ball_2);
static void handle_collision(vector *ball_1, vector *ball_2);


int main(int argc, char *argv[]) {
    // Initialize game window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raylib - basic window");
    SetTargetFPS(60); 

    vector_init(&ball1, (float) SCREEN_WIDTH / 2, (float) SCREEN_HEIGHT / 2);
    vector_init(&ball2, (float) 200, (float) 200);

    // Basic testing
    while (!WindowShouldClose()) {
        update();
        draw();
    }

    // Cleanup
    CloseWindow();
}

static void update() {
    check_keys(&ball1);
    check_positioning(&ball1);
    check_positioning(&ball2);
    if (check_collision(ball1, ball2)) {
        DrawText("Collision detected!", 300, 200, 20, LIGHTGRAY);
        handle_collision(&ball1, &ball2);
    }
    
}

/**
 * This function holds all the draw commands.
 */
static void draw() {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Use W, A, S, D to move!", 190, 200, 20, LIGHTGRAY);
        DrawCircle((int)ball1.x_pos, (int)ball1.y_pos, ball_radius, MAROON);
        DrawCircle((int)ball2.x_pos, (int)ball2.y_pos, ball_radius, GREEN);
    EndDrawing();
}

/**
 * A private helper function that checks for key presses, adjusts the ball as needed.
 */
static void check_keys(vector *ball) {
    float dt = GetFrameTime();
    bool keyDown = false;

    // Check for W key being pressed
    if (IsKeyDown(KEY_W)) {
        ball->y_vel -= (ball_acc - friction_acc) * dt;
        keyDown = true;
    }
    // Check for S key being pressed
    if (IsKeyDown(KEY_S)) {
        ball->y_vel += (ball_acc - friction_acc) * dt;
        keyDown = true;
    }
    // Check for A key being pressed
    if (IsKeyDown(KEY_A)) {
        ball->x_vel -= (ball_acc - friction_acc) * dt;
        keyDown = true;
    }
    // Check for D key being pressed
    if (IsKeyDown(KEY_D)) {
        ball->x_vel += (ball_acc - friction_acc) * dt;
        keyDown = true;
    }

    // Calculate friction from lack of key presses
    if (!keyDown) {
        if (ball->x_vel != 0) {
            ball->x_vel += copysignf(friction_acc * dt, -1 * ball->x_vel);
        }
        if (ball->y_vel != 0) {
            ball->y_vel += copysignf(friction_acc * dt, -1 * ball->y_vel);
        }
    }
}

/**
 * A private helper function to calculate the new positioning of a ball
 */
static void check_positioning(vector *ball) {
    // Calculate new posiitons
    ball->x_pos += ball->x_vel;
    ball->y_pos += ball->y_vel;        

    // Check X posiitoning
    if (ball->x_pos - ball_radius < 0) {
        ball->x_pos = 0 + ball_radius;
        ball->x_vel *= wall_bounce_factor;
    }
    else if (ball->x_pos + ball_radius > SCREEN_WIDTH) {
        ball->x_pos = SCREEN_WIDTH - ball_radius;
        ball->x_vel *= wall_bounce_factor;
    }
    // Check Y positioning
    if (ball->y_pos - ball_radius < 0) {
        ball->y_pos = 0 + ball_radius;
        ball->y_vel *= wall_bounce_factor;
    }
    else if (ball->y_pos + ball_radius > SCREEN_HEIGHT) {
        ball->y_pos = SCREEN_HEIGHT - ball_radius;
        ball->y_vel *= wall_bounce_factor;
    }   
}

/**
 * A helper method that checks if two vectors are colliding. True if so, false if not
 */
static bool check_collision(vector ball_1, vector ball_2) {
    return pow(ball_1.x_pos - ball_2.x_pos, 2) + pow(ball_1.y_pos - ball_2.y_pos, 2) <= pow(2 * ball_radius, 2);
}
static void handle_collision(vector *ball_1, vector *ball_2) {
    float contact_angle = atan2(ball_2->y_pos - ball_1->y_pos, ball_2->x_pos - ball_1->x_pos);

    float ball_1_x_vel = ball_1->x_vel 
                            - ((2 * ball_mass) / (2 * ball_mass)) 
                            * ((vector_dot(*ball_1, *ball_2)) / (pow(fabs(ball_1->x_vel - ball_2->x_vel), 2)))
                            * (ball_1->x_vel - ball_2->x_vel);
    float ball_1_y_vel = ball_1->y_vel 
                            - ((2 * ball_mass) / (2 * ball_mass)) 
                            * ((vector_dot(*ball_1, *ball_2)) / (pow(fabs(ball_1->y_vel - ball_2->y_vel), 2)))
                            * (ball_1->y_vel - ball_2->y_vel);
    
    ball_1->x_vel = ball_1_x_vel;
    ball_1->y_vel = ball_1_y_vel;
}
