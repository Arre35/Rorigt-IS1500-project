/*
    Arvid Björne & Theodor Poli
*/

#include "dtekv-lib.h"
#include "game.h"
#include "pipe.h"
#include "../hardware/timer.h"
#include "../hardware/vga.h"
#include "../hardware/joystick.h"
#include "../hardware/displays.h"
#include "../hardware/switches.h"
#include "../performance.h"

#define COLS 10
#define ROWS 7

static Level levels[5] = {
    {0, 10, 1000, &themes[0]}, // Level 1: 0 holes, 10 ticks per flow animation phase, 1000 tick grace period
    {2, 9, 900, &themes[1]}, // Level 2: 2 holes, 9 ticks per flow animation phase, 900 tick grace period
    {4, 8, 800, &themes[2]},  // Level 3: 4 holes, 6 ticks per flow animation phase, 80 tick grace period
    {8, 7, 700, &themes[3]}, // Level 4: 8 holes, 4 ticks per flow animation phase, 70 tick grace period
    {16, 5, 600, &themes[4]} // Level 5: 16 holes, 3 ticks per flow animation phase, 60 tick grace period
};

int current_level = 1; //The current level being played
static PipeLine pipe_line; //The pipeline for the coming pipes.
Pipe grid[COLS][ROWS]; //Game grid where the game is played.
Fluid fluid; //The fluid that is flowing through the pipes
Position current_square; //The square the player is currently selecting with the selector
GameState game_state = MAIN_MENU; //false = in main menu, true = in game

//int flow_ticks_per_square = FLUID_FLOW_TIME / 20; // Time it takes for fluid to flow through one square/pipe, In ticks, 
//int flow_ticks_per_animation_phase = flow_period_ticks / 20; //Time it takes for fluid to move through one animation phase, In ticks

int flow_counter_phase = 0; // Counter to keep track of flow phase

int grace_period_ticks; // The number of ticks for the grace period.

int flicker_counter = 0;
int flicker_state = 0;

int point_counter;

static PerformanceData accumulator = {0};
int ticks_measured = 0;


void move_up() {
    vga_clear_selector();
    if (current_square.col > 0) {
        current_square.col--;
    }
}

void move_down() {
    vga_clear_selector();
    if (current_square.col < ROWS - 1) {
        current_square.col++;
    }
}

void move_left() {
    vga_clear_selector();
    if (current_square.row > 0) {
        current_square.row--;
    }
}

void move_right() {
    vga_clear_selector();
    if (current_square.row < COLS - 1) {
        current_square.row++;
    }
}

void handle_mid() {
    if (game_state == MAIN_MENU) {
        start_level(); // Start the game when mid button is pressed in main menu
        return;
    } else if (game_state == IN_GAME || game_state == GRACE_PERIOD) {
        place_pipe();
    }
}

void handle_RST() {
    print("RST pressed\n");
    if(game_state == GAME_OVER) {
        game_state = MAIN_MENU; // Reset the game state to main menu
        vga_draw_main_menu();
        flicker_counter = 0;
        flicker_state = 0;
    }
}

void handle_SET() {
    print("SET pressed\n");
    if (game_state == GAME_OVER) {
        if(point_counter >= POINTS_TO_WIN){
            if(current_level > 5) {
                game_state = MAIN_MENU; // If already at the last level, go back to main menu
                current_level = 5;
                vga_draw_main_menu();
                print("You have completed all levels! Returning to main menu.\n");
            } else {
                start_level(); // Start the next level
            }
        } else {
            start_level();
        }
    } else if (game_state == IN_GAME) {
        //Speed up fluid. fix later
    }
}

void update_points(int offset) {
    if(point_counter + offset < 0) {
        point_counter = 0;
    } else {
        point_counter += offset;
    }
    vga_draw_point_bar_inner(point_counter);
    display_number(point_counter);
}

void place_pipe() {
    Pipe *cell = &grid[current_square.row][current_square.col];

    if (cell->has_fluid || cell->replace_ticks > 0) { //the pipe has fluid in it or is undergoing a replace animation, cannot place a new pipe here
            return; // Could add an animation or sound effect here to indicate that the pipe cannot be placed
    }

    Pipe next_pipe = get_next_pipe(&pipe_line); //Pop the next pipe from pipeline

    if(cell->type == PIPE_NONE) {
        *cell = next_pipe;
        vga_draw_pipe(current_square.row, current_square.col, next_pipe.type);
    } else { //If replacing another pipe on that square
        update_points(-5);
        cell->new_pipe = next_pipe.type;
        cell->type = PIPE_NONE;
        cell->replace_ticks = REPLACE_PIPE_DELAY;
    }

    vga_refresh_pipeline();
}


void check_replace_pipe() {
    //Check each square for a current replacement animation and tick down or place pipe
    for(int i = 0; i < COLS; i++) {
        for(int j = 0; j < ROWS; j++) {
            if(grid[i][j].replace_ticks > 0) {
                grid[i][j].replace_ticks--;

                if(grid[i][j].replace_ticks > 0) {
                    vga_draw_replace_animation(i, j);
                } else {
                    grid[i][j] = generate_pipe(grid[i][j].new_pipe);
                    vga_draw_grid_square(i, j);
                    vga_draw_pipe(i, j, grid[i][j].type);
                    }
                } 
            }
     }
}

void flow_to_next_square() {
    int flow_x = fluid.pos.row; //Where the fluid will eventualy flow starting with current location
    int flow_y = fluid.pos.col;
    //print("Fluid is at: ");
    //print_dec(flow_x);
    //print(", ");
    //print_dec(flow_y);
    //print("\n");

    //print("Fluid inside the pipe is flowing in direction: ");

    int outflow_dir = get_outflow_side(grid[flow_x][flow_y], get_opposite_dir(fluid.outflow_direction)); //get the direction the fluid is flowing to
    //print("The fluid will leave the pipe in direction: ");

    switch(outflow_dir) {
        case OPENING_UP:
            //print("UP\n");
            flow_y--;
            break;
        case OPENING_RIGHT:
            //print("RIGHT\n");
            flow_x++;
            break;
        case OPENING_DOWN:
            //print("DOWN\n");
            flow_y++;
            break;
        case OPENING_LEFT:
            //print("LEFT\n");
            flow_x--;
            break;
    }
    //print("Fluid will flow to: ");
    //print_dec(flow_x);
    //print(", ");
    //print_dec(flow_y);
    //print("\n");

    if (flow_x < 0 || flow_x >= COLS || flow_y < 0 || flow_y >= ROWS) {
        fluid_spill(); // The fluid has spilled out of the grid
        //print("Fluid spilled out of the grid!\n");
        return;
    }

    if (can_flow_to(grid[flow_x][flow_y], get_opposite_dir(outflow_dir))) {
        fluid.pos = (Position){flow_x, flow_y};
        grid[flow_x][flow_y].has_fluid = 1; //Mark the current square as having fluid
        fluid.outflow_direction = outflow_dir;
        //print("Fluid flows to the next square!\n");
        update_points(10); //Add points for successfully flowing to the next square
    } else {
        fluid_spill();
        //print("Fluid cannot flow to the next square!\n");
        //print("The next pipe is:");
        switch(grid[flow_x][flow_y].type) {
            case PIPE_NONE:
                //print("PIPE_NONE\n");
                break;
            case PIPE_HORIZONTAL:
                //print("PIPE_HORIZONTAL\n");
                break;
            case PIPE_VERTICAL:
                //print("PIPE_VERTICAL\n");
                break;
            case PIPE_CORNER_UL:
                //print("PIPE_CORNER_UL\n");
                break;
            case PIPE_CORNER_UR:
                //print("PIPE_CORNER_UR\n");
                break;
            case PIPE_CORNER_DL:
                //print("PIPE_CORNER_DL\n");
                break;
            case PIPE_CORNER_DR:
                //print("PIPE_CORNER_DR\n");
                break;
            case PIPE_CROSSING:
                //print("PIPE_CROSSING\n");
                break;
        }
    }
}

void wait() {
    static int wait_counter = 0;

    if(wait_counter < WAIT_START_TICKS) {
        wait_counter++;
        return;
    } else {
        wait_counter = 0;
        game_state = GRACE_PERIOD;
    }
}

void read_sw() { //Reads switches in main menu and sets theme/level
    int val = get_switch_value();
    if(val > 4) {
        val = 0;
    }
    if(val == current_level - 1) { return;}
    current_level = val + 1;
    vga_set_theme(levels[val].theme);
    vga_draw_main_menu();
    flicker_counter = 30;
    flicker_state = 0;
}

void cleanup() {
    if(explosion_animation_phase > 0) { //If currently in explosion animation, wait
        return;
    } 

    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            Pipe current = grid[i][j];
            if(!current.has_fluid && current.type != PIPE_NONE) {
                grid[i][j].type = PIPE_NONE; //Sets to none so that next check doesnt find this square again
                    update_points(-5);
                //Deduct points

                current_square.row = i; //vga_draw_explosion will read from these
                current_square.col = j;

                explosion_animation_phase = 1;
                return;
            }
        }
    }
    game_over(); // End the game when all explosions are done
}

void fluid_spill(){
    // Add an animation for the fluid spilling out from the current pipe
    game_state = CLEANUP;
}

void game_over(){
    game_state = GAME_OVER; // Set the game state to game over
    if (point_counter >= POINTS_TO_WIN) { //Temp value for testing
        //print("You scored ");
        //print_dec(point_counter);
        //print(" points\n");
        if (current_level <= 5) {
            //print("Level completed! Moving to the next level.\n");
            vga_draw_completed_level_screen();
            current_level++; // Move to the next level, check if we need to keep this
            if(current_level <= 5) {
                //print("Moving to level ");
                //print_dec(current_level);
                //print("\n");
                vga_set_theme(levels[current_level - 1].theme); // Set the theme for the next level
            }
        }
        
    } else {
        vga_draw_game_over_screen(); // Draw the game over screen
        //print("Game Over! You scored ");
        //print_dec(point_counter);
        //print(" points\n");
    }

}

void flickering_start_text() {
    if (flicker_counter >= 30) { // Change state every 30 ticks
        flicker_state = !flicker_state; // Toggle state
        flicker_counter = 0; // Reset counter

        if (flicker_state) {
            vga_draw_menu_start(); // Draw the start text
        } else {
            vga_hide_start_text(); // Hide the start text
        }
    }


    flicker_counter++;
}

void read_scripted_input() {
    static int tick_counter = 0;

    int t = tick_counter++;

    // 1. 8x höger (tick 2, 5, 8, 11, 14, 17, 20, 23)
    if (t == 2 || t == 5 || t == 8 || t == 11 ||
        t == 14 || t == 17 || t == 20 || t == 23) {
        move_right();
        return;
    }

    // 2. 1x ner
    if (t == 26) {
        move_down();
        return;
    }

    // 3. 1x place
    if (t == 29) {
        handle_mid();
        return;
    }

    // 4. 1x ner
    if (t == 45) {
        move_down();
        return;
    }

    // 5. 5x place (15 ticks mellan varje så replace-animationen hinner klart)
    if (t == 53 || t == 73 || t == 83 || t == 103 || t == 123) {
        handle_mid();
        return;
    }

    // 6. 1x höger
    if (t == 125) {
        move_right();
        return;
    }

    // 7. 1x upp
    if (t == 127) {
        move_up();
        return;
    }

    // 8. 1x place
    if (t == 130) {
        handle_mid();
        return;
    }

    // 9. 1x ner
    if (t == 146) {
        move_down();
        return;
    }

    // 10. 1x place
    if (t == 149) {
        handle_mid();
        return;
    }

    // 11. 1x ner
    if (t == 165) {
        move_down();
        return;
    }

    // 12. 1x place
    if (t == 168) {
        handle_mid();
        return;
    }

    // 13. 1x vänster
    if (t == 184) {
        move_left();
        return;
    }

    // 14. 1x place
    if (t == 187) {
        handle_mid();
        return;
    }
}


//Updates each tick
void game_tick() {
    if(game_state == MAIN_MENU) {
        read_sw();
        flickering_start_text();
        read_gpio();
        return;
    }

    if(game_state == WAITING) {
        wait();
    }

    if(game_state == CLEANUP) {
        cleanup(); //Explodes away unconnected pipes and deducts points
        vga_draw_explosion(); //Draws the explosion animation
    }

    if(game_state == GAME_OVER) {
        //Check input for SET RST to go main menu or move level
        read_gpio();
        vga_flash_points(point_counter, ((point_counter >= POINTS_TO_WIN) ? VGA_GREEN : VGA_RED));
        return;
    }

    if(game_state == GRACE_PERIOD) {

        read_gpio();

        check_replace_pipe();

        grace_period_ticks--;
        int total = levels[current_level - 1].grace_period_time;
        vga_decrease_flow_delay_bar((total - grace_period_ticks) * 132 / total);

        if(grace_period_ticks <= 0) { //When grace period is done
            game_state = IN_GAME; // Transition to IN_GAME state after grace period
            flow_counter_phase = 0; // Reset the flow counter when the game starts
        }

        vga_draw_selector();

    }

    if(pipeline_animation_phase > 0) {
        vga_draw_pipeline_inner(&pipe_line);
        }

    if(game_state == IN_GAME) {
        if (ticks_measured < 200) {
            reset_perf_regs();
        }

        read_scripted_input();

        //Per animation phase of fluid flow.
        if(flow_counter_phase >= levels[current_level-1].ticks_per_flow_phase) { //20 phases of the animation

            vga_draw_fluid(grid[fluid.pos.row][fluid.pos.col]);

            fluid.flow_phase++;

            if(fluid.flow_phase >= grid[fluid.pos.row][fluid.pos.col].anim_phases) {
                fluid.flow_phase = 0;
                flow_to_next_square();
            }

            flow_counter_phase = 0;

        }

        flow_counter_phase++;

        check_replace_pipe();

        vga_draw_selector();

        if (ticks_measured < 200) {
            PerformanceData data = read_perf_regs();

            accumulator.cycles         += data.cycles;
            accumulator.instret        += data.instret;
            accumulator.mem_instret    += data.mem_instret;
            accumulator.icache_miss    += data.icache_miss;
            accumulator.dcache_miss    += data.dcache_miss;
            accumulator.icache_stalls  += data.icache_stalls;
            accumulator.dcache_stalls  += data.dcache_stalls;
            accumulator.datahaz_stalls += data.datahaz_stalls;
            accumulator.alu_stalls     += data.alu_stalls;

            ticks_measured++;
            if (ticks_measured == 200) {
                print_performance_data(&accumulator);

            }
        }
    
    }
}

void initialize_grid(){
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            grid[i][j] = generate_pipe(PIPE_NONE); // PIPE_NONE indicates an empty cell
        }
    }
}

// x, y: the start point. direction: the side the start point flows out of.
void generate_holes(int x, int y, int direction) {
    // Find the square the start point flows into
    int next_x = x;
    int next_y = y;
    switch (direction) {
        case OPENING_UP:    next_y--; break;
        case OPENING_RIGHT: next_x++; break;
        case OPENING_DOWN:  next_y++; break;
        case OPENING_LEFT:  next_x--; break;
    }

    int hole_count = levels[current_level - 1].holes;
    for (int i = 0; i < hole_count; i++) {
        int hole_x, hole_y;
        // Re-roll until the hole is not on the start point, the next square, or an existing hole
        do {
            hole_x = (get_random_int() % (COLS - 2)) + 1;
            hole_y = (get_random_int() % (ROWS - 2)) + 1;
        } while ((hole_x == x && hole_y == y) ||
                 (hole_x == next_x && hole_y == next_y) ||
                 grid[hole_x][hole_y].has_fluid);

        grid[hole_x][hole_y] = generate_pipe(PIPE_NONE);
        grid[hole_x][hole_y].has_fluid = 1; // Ensure that holes are marked as having fluid to prevent pipe placement
    }
}


void generate_start_point_and_holes() {
    int x = (get_random_int() % (COLS - 2)) + 1;
    int y = (get_random_int() % (ROWS -2)) + 1;
    int outflow_direction = 1 << (get_random_int() % 4);

    fluid.pos = (Position) {x, y};
    fluid.outflow_direction = outflow_direction;

    grid[x][y] = generate_pipe(outflow_direction);
    grid[x][y].has_fluid = 1;

    generate_holes(x, y, outflow_direction);
}


static char pipe_to_char(Pipetype type) {
    switch (type) {
        case PIPE_NONE:       return '.';
        case PIPE_HORIZONTAL: return '-';
        case PIPE_VERTICAL:   return '|';
        case PIPE_CORNER_UL:  return 'J';   /* connects up + left    */
        case PIPE_CORNER_UR:  return 'L';   /* connects up + right   */
        case PIPE_CORNER_DL:  return '7';   /* connects down + left  */
        case PIPE_CORNER_DR:  return 'F';   /* connects down + right */
        case PIPE_CROSSING:   return '+';
        default:              return '?';   /* unknown value: something is wrong */
    }
}



//When the player clicks on start game in the menu
void start_level() {

    game_state = WAITING; // Set the game state to grace period
    //Gives the current timer snapshot as a random seed for pipe.c to use
    unsigned int timer_snapshot = get_timer_snapshot();
    
    set_random_seed(12345678); //Same seed each time for testing

    vga_draw_background();
    //Fill the pipeline with 5 random pipes
    init_pipeline(&pipe_line);
    vga_draw_pipeline_frame();
    vga_draw_pipeline_inner(&pipe_line);
    vga_refresh_pipeline();
    vga_draw_flow_delay_bar();
    vga_draw_point_bar();

    initialize_grid(); // Initialize the grid with the empty pipe type (PIPE_NONE)
    generate_start_point_and_holes(); // Generate a starting point and holes
    vga_draw_grid(COLS, ROWS);
    vga_draw_standard_grid_frame();
    point_counter = 0; // Reset the point counter for the new level
    update_points(0); //Trigger graphical and hex point display
    current_square = (Position){0, 0}; // Start at the top-left corner of the grid
    fluid.flow_phase = 0;
    flow_counter_phase = 0;

    grace_period_ticks = levels[current_level - 1].grace_period_time; // Reset the grace period counter to 3 seconds

}