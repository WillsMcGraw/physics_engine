// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Header Files
#include "vector.h"
#include "basic_vector.h"
#include "record.h"
#include "raylib.h"
#include "config.h"

// Constants
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 400

// Global Variables
vector *vec_array = NULL;
int num_vectors = 0;
// vector ball1;
// vector ball2;
// vector ball3;
float ball_acc = 10.0f; // 10 Pixels per second per second
float friction_acc = 0.5; // 3 Pixels per second per second
float ball_radius = 30; // 30 Pixel radius
float wall_bounce_factor = -0.95;
float ball_mass = 1;

record *vectors_array[NUM_BALLS];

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

    vec_array = calloc(15, sizeof(vector));

    vector ball1;
    vector ball2;
    vector ball3;
    vector_init(&ball1, (float) SCREEN_WIDTH / 2, (float) SCREEN_HEIGHT / 2, ball_mass, true);
    vector_init(&ball2, (float) 200, (float) 200, ball_mass, false);
    vector_init(&ball3, (float) 600, (float) 200, ball_mass, false);

    vec_array[0] = ball1;
    vec_array[1] = ball2;
    vec_array[2] = ball3;
    num_vectors += 3;

    // Basic testing
    while (!WindowShouldClose()) {
        update();
        draw();
    }

    // Cleanup
    CloseWindow();
}

static void update() {
    for (int i = 0; i < num_vectors; i++) {
        check_keys(&vec_array[i]);
        check_positioning(&vec_array[i]);
    }

    if (check_collision(vec_array[0], vec_array[1])) {
        handle_collision(&vec_array[0], &vec_array[1]);
    }
    if (check_collision(vec_array[0], vec_array[2])) {
        handle_collision(&vec_array[0], &vec_array[2]);
    }
    if (check_collision(vec_array[1], vec_array[2])) {
        handle_collision(&vec_array[1], &vec_array[2]);
    }
    
}

/**
 * This function holds all the draw commands.
 */
static void draw() {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Use W, A, S, D to move!", 190, 200, 20, LIGHTGRAY);

        for (int i = 0; i < num_vectors; i++) {
            if (i == 0) {
                DrawCircle((int)vec_array[i].x_pos, (int)vec_array[i].y_pos, ball_radius, MAROON);
            }
            else {
                DrawCircle((int)vec_array[i].x_pos, (int)vec_array[i].y_pos, ball_radius, GREEN);
            }
        }
        // DrawCircle((int)ball1.x_pos, (int)ball1.y_pos, ball_radius, MAROON);
        // DrawCircle((int)ball2.x_pos, (int)ball2.y_pos, ball_radius, GREEN);
        // DrawCircle((int)ball3.x_pos, (int)ball3.y_pos, ball_radius, GREEN);
    EndDrawing();
}

/**
 * A private helper function that checks for key presses, adjusts the ball as needed.
 */
static void check_keys(vector *ball) {
    float dt = GetFrameTime();
    bool keyDown = false;

    // Only the main ball should be moved with keys
    if (ball->is_main) {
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

/**
 * A helper method to handle vector collisions should they happen.
 */
static void handle_collision(vector *vec1, vector *vec2) {
    // Calculate our normal and unit normal vector
    basic_vector normal_vector;
    basic_vector *norm_vec = &normal_vector;
    basic_vector_init(norm_vec, vec2->x_pos - vec1->x_pos, vec2->y_pos - vec1->y_pos);
    fprintf(stdout, "Normal Vector:\n");
    bv_to_string(*norm_vec);

    float distance = sqrtf(norm_vec->x * norm_vec->x + norm_vec->y * norm_vec->y);

    basic_vector unit_normal_vector;
    basic_vector *u_norm_vec = &unit_normal_vector;
    basic_vector_init(u_norm_vec, norm_vec->x / distance, norm_vec->y / distance);
    fprintf(stdout, "Unit Normal Vector:\n");
    bv_to_string(*u_norm_vec);

    // Calculate unit tangent vector
    basic_vector unit_tangent_vector;
    basic_vector *u_tan_vec = &unit_tangent_vector;
    basic_vector_init(u_tan_vec, -1 * u_norm_vec->y, u_norm_vec->x);
    fprintf(stdout, "Unit Tangent Vector:\n");
    bv_to_string(*u_tan_vec);

    // Calculate normal speeds
    float vec1_normal_speed = vec1->x_vel * u_norm_vec->x + vec1->y_vel * u_norm_vec->y;
    float vec2_normal_speed = vec2->x_vel * u_norm_vec->x + vec2->y_vel * u_norm_vec->y;

    fprintf(stdout, "Vector 1 Normal Speed: %f\n", vec1_normal_speed);
    fprintf(stdout, "Vector 2 Normal Speed: %f\n", vec2_normal_speed);

    // Calculate tangent speeds
    float vec1_tangent_speed = vec1->x_vel * u_tan_vec->x + vec1->y_vel * u_tan_vec->y;
    float vec2_tangent_speed = vec2->x_vel * u_tan_vec->x + vec2->y_vel * u_tan_vec->y;

    fprintf(stdout, "Vector 1 Tangent Speed: %f\n", vec1_tangent_speed);
    fprintf(stdout, "Vector 2 Tangent Speed: %f\n", vec2_tangent_speed);

    // Calculate new normal vecotrs
    float vec1_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec2->mass * 1) * (vec2_normal_speed - vec1_normal_speed) ) / (vec1->mass + vec2->mass);
    float vec2_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec1->mass * 1) * (vec1_normal_speed - vec2_normal_speed) ) / (vec1->mass + vec2->mass);

    fprintf(stdout, "Vector 1 New Normal: %f\n", vec1_new_normal);
    fprintf(stdout, "Vector 2 New Normal: %f\n\n", vec2_new_normal);

    // Calculate new vectors
    vec1->x_vel = u_norm_vec->x * vec1_new_normal + u_tan_vec->x * vec1_tangent_speed;
    vec1->y_vel = u_norm_vec->y * vec1_new_normal + u_tan_vec->y * vec1_tangent_speed;

    vec2->x_vel = u_norm_vec->x * vec2_new_normal + u_tan_vec->x * vec2_tangent_speed;
    vec2->y_vel = u_norm_vec->y * vec2_new_normal + u_tan_vec->y * vec2_tangent_speed;

    // Reset acceleration
    vec1->x_acc = 0;
    vec1->y_acc = 0;

    vec2->x_acc = 0;
    vec2->y_acc = 0;

    to_string(*vec1);
    to_string(*vec2);
}

static void initialize_vectors_and_array() {
    int x = 100;
    int y = (float) SCREEN_HEIGHT / 2;

    for (int i = 0; i < NUM_BALLS; i++) {
        vector ball;
        if (i == 0) {
            vector_init(&ball, x, y, ball_mass, true);
        }
        else {
            vector_init(&ball, x, y, ball_mass, false);
        }
        record *rec = record_init(ball, i);        
        vectors_array[i] = rec;
    }
}

/*

    vector ball1;
    vector ball2;
    vector ball3;
    vector_init(&ball1, (float) SCREEN_WIDTH / 2, (float) SCREEN_HEIGHT / 2, ball_mass, true);
    vector_init(&ball2, (float) 200, (float) 200, ball_mass, false);
    vector_init(&ball3, (float) 600, (float) 200, ball_mass, false);

*/