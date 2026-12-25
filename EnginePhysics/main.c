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
u_grid *grid;

vector *vec_array;
int num_vectors = 0;

int *tombstone_indices;
int num_tombstones;

float ball_acc = 20.0f; // 10 Pixels per second per second
float friction_acc = 0.2; // 3 Pixels per second per second
float ball_radius = 100; // 30 Pixel radius
float wall_bounce_factor = -0.95;
float ball_mass = 1;
float max_speed = 10.0f;

// Enumerators

typedef enum {
    LEFT_ALIGNED,
    CENTER_ALIGNED,
    RIGHT_ALIGNED
} alignment;

// Declarations
Rectangle draw_text_box_from_center(char *text, alignment align, float x_centerpoint, float y_centerpoint, float width, float height, float left_padding, float right_padding, float up_padding,  float down_padding, Color color, Color border_color, float border_width);
Rectangle draw_text_box(char *text, alignment align, float x, float y, float width, float height, float left_padding, float right_padding, float up_padding,  float down_padding, Color color, Color border_color, float border_width);
void pilot_simulation(int num_balls);
void create_delete_simulation();
static void update();
static void draw_pilot();
static void draw_create_delete();
static void check_keys(vector *ball);
static void check_positioning(vector *ball);
static void check_max_speed(vector *ball);
static bool is_mouse_intersecting_ball(vector ball);
static float get_random_impulse();



int main(int argc, char *argv[]) {
    // Initialize game window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raylib - basic window");
    SetTargetFPS(60); 

    // Text to be written on the simulation buttons
    char pilot_text[] = "Pilot Simulation"; 
    char command_text[] = "Create & Delete Simulation";
    char three_body_text[] = "3 Body Problem Simulation";

    // Arrays to hold the simulation text and buttons
    char *text_list[] = {pilot_text, command_text, three_body_text};
    int num_simulations = 3;
    Rectangle button_list[num_simulations];

    while (!WindowShouldClose()) {
        ClearBackground(RAYWHITE);

        Vector2 mouse = GetMousePosition();

        // Check if any of the buttons are being pressed
        if (CheckCollisionPointRec(mouse, button_list[0]) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            pilot_simulation(NUM_BALLS);
        } 
        else if (CheckCollisionPointRec(mouse, button_list[1]) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            create_delete_simulation();
        }
        else if (CheckCollisionPointRec(mouse, button_list[2]) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            // 3 BODY PROBLEM SIMULATION
        }

        // Draw buttons
        BeginDrawing();
            for (int i = 0; i < num_simulations; i++) {
                button_list[i] = draw_text_box_from_center(text_list[i], LEFT_ALIGNED, (float) SCREEN_WIDTH / 2, (float) 200 + 200 * i, (float) SCREEN_WIDTH / 4, 60.0f, 5.0f, 5.0f, 5.0f, 5.0f, RAYWHITE, MAROON, 5.0f);
            }
        EndDrawing();
    }

    CloseWindow();
}

/**
 * Draw a text box based on a specific centerpoint
 */
Rectangle draw_text_box_from_center(char *text, alignment align, float x_centerpoint, float y_centerpoint, float width, float height, float left_padding, float right_padding, float up_padding,  float down_padding, Color color, Color border_color, float border_width) {
    float x = x_centerpoint - width / 2;
    float y = y_centerpoint - height / 2;

    return draw_text_box(text, align, x, y, width, height, left_padding, right_padding, up_padding, down_padding, color, border_color, border_width);
}

/**
 * Draw a text box with the given padding and given border
 */
Rectangle draw_text_box(char *text, alignment align, float x, float y, float width, float height, float left_padding, float right_padding, float up_padding, float down_padding, Color color, Color border_color, float border_width) {
    float inner_box_x = x + border_width;
    float inner_box_y = y + border_width;
    float inner_box_width = width - 2 * border_width;
    float inner_box_height = height - 2 * border_width;
    
    Rectangle border_rec = {x, y, width, height};
    Rectangle inner_rec = {inner_box_x, inner_box_y, inner_box_width, inner_box_height};

    DrawRectangleRec(border_rec, border_color);
    DrawRectangleRec(inner_rec, color);

    switch (align) {
        case LEFT_ALIGNED:
            float text_box_x = inner_box_x + left_padding;
            float text_box_y = inner_box_y + up_padding;
            float text_box_width = inner_box_width - left_padding - right_padding;
            float text_box_height = inner_box_height - left_padding - right_padding;

            DrawText(text, text_box_x, text_box_y, 16, BLACK);
            break;
        case CENTER_ALIGNED:

    }
    

    return border_rec;
}


void pilot_simulation(int num_balls) {
    vec_array = calloc(num_balls, sizeof(vector));

    // Initialize the grid
    int x_cells = SCREEN_WIDTH / (ball_radius * 2);
    int y_cells = SCREEN_HEIGHT / (ball_radius * 2);
    grid = grid_init(NUM_BALLS, x_cells, y_cells);
    rebuild(grid);

    vector main_ball;
    vector_init(&main_ball, ball_radius, ball_radius, ball_mass, true);
    vec_array[0] = main_ball;
    num_vectors++;
    insert(0, grid);
    
    for (int i = 1; i < num_balls; i++) {
        vector ball;
        vector_init(&ball, (float) (((i % 10) + 1) * (ball_radius + 2) * 2), (float) (ball_radius + 2) * 2 * ((i / 10) + 1), ball_mass, false);
        vec_array[i] = ball;
        num_vectors++;
        insert(i, grid);
    }

    // Basic testing
    while (!WindowShouldClose()) {
        update();
        draw_pilot();
    }

    // Cleanup
    grid_clean_up(grid);
    free(vec_array);
    num_vectors = 0;
}

void create_delete_simulation() {
    // Initialize the arrays
    vec_array = calloc(MAX_C_D_BALLS, sizeof(vector));
    tombstone_indices = calloc(MAX_C_D_BALLS, sizeof(int));

    // Initialize the grid
    int x_cells = SCREEN_WIDTH / (ball_radius * 2);
    int y_cells = SCREEN_HEIGHT / (ball_radius * 2);
    grid = grid_init(MAX_C_D_BALLS, x_cells, y_cells);
    rebuild(grid);

    // Initialize a variable to track if the left mouse button is pressed
    bool left_is_pressed = false;
    bool is_holding_vector = false;

    while (!WindowShouldClose()) {
        // If the mouse button is pressed, mark it true
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            left_is_pressed = true;
        }

        bool ball_intersection = false;
        // Iterate through every vector and check if the mouse is intersecting it
        for (int i = 0; i < num_vectors; i++) {
            // If mouse is intersecting, check for left and right clicks
            if (!vec_array[i].is_tombstone && is_mouse_intersecting_ball(vec_array[i])) {
                ball_intersection = true;
                // If right mouse button is clicked, remove the vector
                if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                    remove_vector(i, grid);
                    // If this is the most recently added vector, remove it
                    if (i == num_vectors - 1) {
                        num_vectors--;
                    }
                    // Remove is and replace it with a tombstone
                    else {
                        // Create the tombstone vector and add it to the list
                        vector vec = vec_array[i];
                        vec.is_tombstone = true;
                        vec_array[i] = vec;

                        // Mark the tombstone location
                        tombstone_indices[num_tombstones] = i;
                        num_tombstones += 1;
                    }
                }
            }
        }

        Vector2 mouse = GetMousePosition();

        if (is_holding_vector) {
            is_holding_vector = false;
        }

        if (ball_intersection && !is_holding_vector) {
            left_is_pressed = false;
            is_holding_vector = true;

            for (int i = 0; i < num_vectors; i++) {
                if (!vec_array[i].is_tombstone && is_mouse_intersecting_ball(vec_array[i])) {
                    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                        float dt = GetFrameTime(); 
                        
                        vector new_vec = vec_array[i];
                        // new_vec.x_vel = (mouse.x - vec_array[i].x_pos) * dt;
                        // new_vec.y_vel = (mouse.y - vec_array[i].y_pos) * dt;
                        new_vec.x_pos = mouse.x;
                        new_vec.y_pos = mouse.y;

                        vec_array[i] = new_vec;
                    }
                }
            }
        }
        // If left mouse button is clicked when it is not intersecting a ball
        else if (!ball_intersection && IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && left_is_pressed && grid->num_balls < grid->max_num_balls) {
            // Initialize the newly added vector
            vector ball;
            vector_init(&ball, (float) mouse.x, (float) mouse.y, ball_mass, false);
            ball.x_vel = get_random_impulse();
            ball.y_vel = get_random_impulse();

            // If there are no tombstones, add the next vector to the end of the list
            if (num_tombstones == 0) {
                vec_array[num_vectors] = ball;
                insert(num_vectors, grid);
                num_vectors += 1;
            }

            // There are tombstones to replace, replace htem
            else {
                num_tombstones -= 1;
                int insert_index = tombstone_indices[num_tombstones];

                vec_array[insert_index] = ball;
                insert(insert_index, grid);
            }
            
            left_is_pressed = false;
        }

        update();
        draw_create_delete();
    }

    // Clean up
    grid_clean_up(grid);
    free(vec_array);
    free(tombstone_indices);
    num_vectors = 0;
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
 * This function holds all the draw commands for the pilot simulation.
 */
static void draw_pilot() {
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
 * This function holds all the draw commands for the create & delete simulation.
 */
static void draw_create_delete() {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Left click to add a circle, right click to delete a circle!", 190, 200, 20, LIGHTGRAY);

        for (int i = 0; i < num_vectors; i++) {
            if (vec_array[i].is_tombstone) {
                continue;
            }
            
            DrawCircle((int)vec_array[i].x_pos, (int)vec_array[i].y_pos, ball_radius, YELLOW);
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
    if (!keyDown && !ball->is_tombstone) {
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
    if (ball->is_tombstone) {
        return;
    }
    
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

/**
 * A function that checks if the mouse is hovering over a ball vector.
 */
static bool is_mouse_intersecting_ball(vector ball) {
    Vector2 mouse = GetMousePosition();

    float x_dist = ball.x_pos - mouse.x;
    float y_dist = ball.y_pos - mouse.y;

    float distance = sqrtf(x_dist * x_dist + y_dist * y_dist);

    return distance <= ball_radius;
}

/**
 * Returns a random float between [-max_speed, max_speed]
 */
static float get_random_impulse() {
    float random = (float) ((rand() % (int) (max_speed * 2 + 1)) + 1) - max_speed;
    printf("%f", random);
    return random;
}