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
#include "uniform_grid.h"

// Global Variables
vector *vec_array;
int num_vectors = 0;
float ball_acc = 20.0f; // 10 Pixels per second per second
float friction_acc = 0.2; // 3 Pixels per second per second
float ball_radius = 20; // 30 Pixel radius
float wall_bounce_factor = -0.95;
float ball_mass = 1;
float max_speed = 10.0f;

u_grid *grid;

// Declarations
void draw_text_box_from_center(char *text, float x_centerpoint, float y_centerpoint, float width, float height, float left_padding, float right_padding, float up_padding,  float down_padding, Color color, Color border_color, float border_width);
void draw_text_box(char *text, float x, float y, float width, float height, float left_padding, float right_padding, float up_padding,  float down_padding, Color color, Color border_color, float border_width);
void pilot_simulation();
static void update();
static void draw();
static void check_keys(vector *ball);
static void check_positioning(vector *ball);
static void check_max_speed(vector *ball);


int main(int argc, char *argv[]) {
    // Initialize game window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raylib - basic window");
    SetTargetFPS(60); 

    Rectangle pilot_button_rec = {(float) (SCREEN_WIDTH / 2) - BUTTON_SIZE_X, (float) (SCREEN_HEIGHT / 2) - BUTTON_SIZE_Y, (float) 2 * BUTTON_SIZE_X, (float) BUTTON_SIZE_Y};
    Rectangle pilot_text_rec = {pilot_button_rec.x + 4, pilot_button_rec.y + 4, pilot_button_rec.width - 4, pilot_button_rec.height - 4};
    char pilot_text[] = "Pilot Simulation"; 


    Vector2 last_mouse = {0.0f, 0.0f};
    Color borderColor = Fade(MAROON, 0.4f);
    Font font = GetFontDefault(); 

    while (!WindowShouldClose()) {
        ClearBackground(RAYWHITE);

        Vector2 mouse = GetMousePosition();

        if (CheckCollisionPointRec(mouse, pilot_button_rec)) {
            borderColor = MAROON;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                pilot_simulation();
            }
        } 
        else {
            borderColor = Fade(MAROON, 0.4f);
        }
        BeginDrawing();
            DrawRectangleRec(pilot_button_rec, WHITE);
            DrawText(pilot_text, (float) (SCREEN_WIDTH / 2) - BUTTON_SIZE_X / 2, (float) (SCREEN_HEIGHT / 2) - BUTTON_SIZE_Y / 2, 12, BLACK);
        EndDrawing();
    }

    pilot_simulation();
}

/**
 * Draw a text box based on a specific centerpoint
 */
void draw_text_box_from_center(char *text, float x_centerpoint, float y_centerpoint, float width, float height, float left_padding, float right_padding, float up_padding,  float down_padding, Color color, Color border_color, float border_width) {
    float x = x_centerpoint - width / 2;
    float y = y_centerpoint - height / 2;

    draw_text_box(text, x, y, width, height, left_padding, right_padding, up_padding, down_padding, color, border_color, border_width);
}

/**
 * Draw a text box with the given padding and given border
 */
void draw_text_box(char *text, float x, float y, float width, float height, float left_padding, float right_padding, float up_padding, float down_padding, Color color, Color border_color, float border_width) {
    float inner_box_x = x + border_width;
    float inner_box_y = y + border_width;
    float inner_box_width = width - 2 * border_width;
    float inner_box_height = width - 2 * border_width;

    float text_box_x = inner_box_x + left_padding;
    float text_box_y = inner_box_y + up_padding;
    float text_box_width = inner_box_width - left_padding - right_padding;
    float text_box_height = inner_box_height - left_padding - right_padding;
    
    DrawRectangle(x, y, width, height, border_color);
    DrawRectangle(inner_box_x, inner_box_y, inner_box_width, inner_box_height, color);
    DrawText(text, text_box_x, text_box_y, 16, BLACK);
}


void pilot_simulation() {
    vec_array = calloc(NUM_BALLS, sizeof(vector));

    vector main_ball;
    vector_init(&main_ball, ball_radius, ball_radius, ball_mass, true);
    vec_array[0] = main_ball;
    num_vectors++;
    
    for (int i = 1; i < NUM_BALLS; i++) {
        vector ball;
        vector_init(&ball, (float) (((i % 34) + 1) * (ball_radius + 2) * 2), (float) (ball_radius + 2) * 2 * ((i / 34) + 1), ball_mass, false);
        vec_array[i] = ball;
        num_vectors++;
    }

    grid = grid_init();
    rebuild(grid);

    // Basic testing
    while (!WindowShouldClose()) {
        update();
        draw();
    }

    // Cleanup
    CloseWindow();
}

/**
 * Update the drawn window every frame
 */
static void update() {
    for (int i = 0; i < num_vectors; i++) {
        check_keys(&vec_array[i]);
        check_positioning(&vec_array[i]);
        check_max_speed(&vec_array[i]);
    }

    rebuild(grid);
    check_collisions(grid);    

    DrawFPS(10, 10);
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

static void check_max_speed(vector *ball) {
    if (ball->x_vel >= max_speed) {
        ball->x_vel = max_speed;
    }

    if (ball->y_vel >= max_speed) {
        ball->y_vel = max_speed;
    }
}