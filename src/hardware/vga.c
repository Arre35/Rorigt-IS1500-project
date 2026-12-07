/* vga.c
    Authors: Arvid Björne, Theodor Poli
    Most graphical work in this file done by Arvid
    Theodor made the blinking start text animation and 
*/

#include "vga.h"
#include "../res/sprites.h"
#include "../game/game.h"

//Pointer to screenbuffer. 320 x 240 pixels
static volatile unsigned char *const screenbuffer = (volatile unsigned char*) 0x08000000; 
const Theme *current_theme = &themes[0]; //First theme
int pipeline_animation_phase = 0; //0 means no current animation, animation has stages 1-10
int selector_animation_phase = 0; //Always spinning, animation has stages 0-3
int explosion_animation_phase = 0; //0 means no current animation, anim Has stages 1-4
int point_text_animation_phase = 0; //Alternates between 0 and 1

static const unsigned char menu_bg_colors[5] = { 0x04, 0x25, 0x25, 0x04, 0x24 };

void vga_fill_screen(unsigned char color) {
    for(int y = 0; y < VGA_HEIGHT; y++) {
        for(int x = 0; x < VGA_WIDTH; x++) {
            screenbuffer[y * VGA_WIDTH + x] = color;
        }
    } 
}

void vga_set_pixel(int x, int y, unsigned char color) {
    if(x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
        return;
    }

    if(color == VGA_TRANSPARENT) {
        return;
    }

    screenbuffer[y * VGA_WIDTH + x] = color;
}

unsigned char vga_get_pixel(int x, int y) {
    return screenbuffer[y * VGA_WIDTH + x];
}

//Draw a filled rectangle. starting top left corner (x,y) to bottom right corner (u, v)
void vga_draw_rect(int x, int y, int u, int v, unsigned char color) {
    for(int y_st = y; y_st < v; y_st++) {
        for(int x_st = x; x_st < u; x_st++) {

            vga_set_pixel(x_st, y_st, color);
        }
    } 
}

void vga_set_theme(const Theme *theme) {
    current_theme = theme;
}

void vga_draw_background() {
    vga_draw_sprite(0, 0, *current_theme->sprite_game_bg);
}

void vga_draw_digit(int digit, int x, int y, unsigned char color) {
    switch (digit) {
        case 0:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            vga_draw_rect(x,     y,     x + 2, y + 10, color); // vänster
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            break;
        case 1:
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            break;
        case 2:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x + 4, y,     x + 6, y + 6,  color); // uppe höger
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x,     y + 4, x + 2, y + 10, color); // nere vänster
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            break;
        case 3:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            break;
        case 4:
            vga_draw_rect(x,     y,     x + 2, y + 6,  color); // uppe vänster
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            break;
        case 5:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x,     y,     x + 2, y + 6,  color); // uppe vänster
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x + 4, y + 4, x + 6, y + 10, color); // nere höger
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            break;
        case 6:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x,     y,     x + 2, y + 10, color); // vänster
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x + 4, y + 4, x + 6, y + 10, color); // nere höger
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            break;
        case 7:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            break;
        case 8:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            vga_draw_rect(x,     y,     x + 2, y + 10, color); // vänster
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            break;
        case 9:
            vga_draw_rect(x,     y,     x + 6, y + 2,  color); // topp
            vga_draw_rect(x,     y,     x + 2, y + 6,  color); // uppe vänster
            vga_draw_rect(x,     y + 4, x + 6, y + 6,  color); // mitten
            vga_draw_rect(x + 4, y,     x + 6, y + 10, color); // höger
            vga_draw_rect(x,     y + 8, x + 6, y + 10, color); // botten
            break;
    }
}

void vga_draw_number(int number, int x, int y, unsigned char color) {

    if(number < 0) { number = 0;}
    int digits[4];
    int digit_count = 0;

    do {
        digits[digit_count++] = number % 10;
        number /= 10;
    } while (number > 0 && digit_count < 4);

    for (int i = digit_count - 1; i >= 0; i--) {
        vga_draw_digit(digits[i], x, y, color);
        x += 8;
    }
}


//Draw a sprite, which is represented as a sequence of pixels. x,y is top-left corner
void vga_draw_sprite(int x, int y, Sprite sprite) {
    for(int  y0 = 0; y0 < sprite.height; y0++) {

        if(y + y0 < 0 || y + y0 >= 240) { //Do not do anything if pixels are out of bounds of the screen
            continue;
        }

        for(int x0 = 0; x0 < sprite.width; x0++) {

            if(x + x0 < 0 || x + x0 >= 320) { //Do not do anything if pixels are out of bounds of the screen
                continue;
            }

            unsigned char current_pixel_color = sprite.pixels_arr[y0 * sprite.width + x0];

            if(current_pixel_color != VGA_TRANSPARENT) {

                vga_set_pixel(x + x0, y + y0, current_pixel_color);
            }  
        }
    } 
}

void vga_draw_menu_start() {
    vga_draw_sprite(VGA_MENU_START_POS.x, VGA_MENU_START_POS.y, *current_theme->sprite_start_text);
}

void vga_hide_start_text() {
    int x = VGA_MENU_START_POS.x;
    int y = VGA_MENU_START_POS.y;

    vga_draw_rect(x, y,
                  x + current_theme->sprite_start_text->width,     /* 104 + 112 = 216 */
                  y + current_theme->sprite_start_text->height,    /* 117 + 30  = 147 */
                  menu_bg_colors[current_theme->level - 1]);
}

void vga_draw_grid_square(int m, int n) {
    vga_draw_sprite(m * 20 + VGA_GRID_POS.x, n * 20 + VGA_GRID_POS.y, *current_theme->sprite_empty_square);
}

//Draws a grid of empty boxes. Starting from top left corner VGA_GRID_POS. Grid has (m x n) boxes. Standard game is 10x7
//Also places the starting point pipe
void vga_draw_grid(int m, int n) {
    for(int j = 0; j < n; j++) {
        for(int i = 0; i < m; i++) {
            vga_draw_grid_square(i, j);

            if(grid[i][j].has_fluid && !(fluid.pos.row == i && fluid.pos.col == j))
            {
                vga_draw_sprite(i * 20 + VGA_GRID_POS.x,  j * 20 + VGA_GRID_POS.y, *current_theme->sprite_broken_square);
            }

            //Starting point pipe
            if(fluid.pos.row == i && fluid.pos.col == j) {
                switch(fluid.outflow_direction) {
                    case 0b0001: //Up
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, *current_theme->sprite_start_pipe_up);
                        break;
                    case 0b0010: //Right
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, *current_theme->sprite_start_pipe_right);
                        break;
                    case 0b0100: //Down
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, *current_theme->sprite_start_pipe_down);
                        break;
                    case 0b1000: //Left
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, *current_theme->sprite_start_pipe_left);
                        break;
                }
            }
        }
    }
}

//Frame is adapted for a standard 10x7 grid
void vga_draw_standard_grid_frame() {
    vga_draw_sprite(VGA_GRID_POS.x, VGA_GRID_POS.y - 4, *current_theme->sprite_grid_frame_top);
    vga_draw_sprite(VGA_GRID_POS.x, VGA_GRID_POS.y + 140, *current_theme->sprite_grid_frame_bottom);
    vga_draw_sprite(VGA_GRID_POS.x - 4, VGA_GRID_POS.y - 4, *current_theme->sprite_grid_frame_left);
    vga_draw_sprite(VGA_GRID_POS.x + 200, VGA_GRID_POS.y - 4, *current_theme->sprite_grid_frame_right);
}

/* The fill colour inside the bar, taken from the middle of the sprite,
   so it is right for every theme. */
static unsigned char point_bar_inner_color(void) {
    const Sprite *bar = current_theme->sprite_point_bar;
    return bar->pixels_arr[(bar->height / 2) * bar->width + bar->width / 2];
}

/* Draw the whole bar: frame, label and current points. Call when a level starts. */
void vga_draw_point_bar() {
    vga_draw_sprite(POINT_BAR_X, POINT_BAR_Y, *current_theme->sprite_point_bar);
    vga_draw_sprite(POINT_TEXT_X, POINT_TEXT_Y, sprite_points_text);
    vga_draw_point_bar_inner(point_counter);
}

/* Redraw only the number. Call every time point_counter changes. */
void vga_draw_point_bar_inner(int points) {
    if (points > 999) points = 999;

    /* erase the old number with the bar's own fill colour */
    vga_draw_rect(POINT_NUMBER_X, POINT_NUMBER_Y,
                  POINT_NUMBER_X + POINT_MAX_DIGITS * 8, POINT_NUMBER_Y + 10,
                  point_bar_inner_color());

    vga_draw_number(points, POINT_NUMBER_X, POINT_NUMBER_Y, VGA_WHITE);
}

static void vga_draw_pipe_at_pixel(int x, int y, Pipetype pipe_type) {
    switch(pipe_type) {
        case PIPE_CORNER_UL:
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_corner_ul);
            break;
        case PIPE_CORNER_UR: 
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_corner_ur);
            break;
        case PIPE_CORNER_DL: 
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_corner_dl);
            break;
        case PIPE_CORNER_DR: 
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_corner_dr);
            break;
        case PIPE_VERTICAL: 
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_vertical);
            break;
        case PIPE_HORIZONTAL: 
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_horizontal);
            break;
        case PIPE_CROSSING: 
            vga_draw_sprite(x, y, *current_theme->sprite_pipe_crossing);
            break;
    }
}

//(m,n) are the grid square coordinates, not pixels
void vga_draw_pipe(int m, int n, Pipetype pipe_type) {
    int x = VGA_GRID_POS.x + m * 20;
    int y = VGA_GRID_POS.y + n * 20;
    vga_draw_pipe_at_pixel(x, y, pipe_type);
}

void vga_draw_pipeline_frame() {
    vga_draw_sprite(VGA_PIPELINE_POS.x, VGA_PIPELINE_POS.y + 16, *current_theme->sprite_pipeline_frame_left);
    vga_draw_sprite(VGA_PIPELINE_POS.x + 24, VGA_PIPELINE_POS.y + 16, *current_theme->sprite_pipeline_frame_right);
    vga_draw_sprite(VGA_PIPELINE_POS.x + 4, VGA_PIPELINE_POS.y + 116, *current_theme->sprite_pipeline_frame_bottom);
    vga_draw_sprite(VGA_PIPELINE_POS.x, VGA_PIPELINE_POS.y, *current_theme->sprite_pipeline_frame_top_pipe);
}

//phase = animation phase
void vga_draw_pipeline_inner(PipeLine *pl) {
    int offset_y = -20 + (pipeline_animation_phase * 2);

    vga_draw_rect(VGA_PIPELINE_POS.x + 4, VGA_PIPELINE_POS.y + 16, VGA_PIPELINE_POS.x + 24, VGA_PIPELINE_POS.y + 116, VGA_BLACK);

    for(int i = 0; i < 5; i++) {
        int pipeline_index = (pl->front + i) % 5;
        int pipe_y = VGA_PIPELINE_POS.y + 16 + offset_y + (20 * (4 - i)); 

        vga_draw_sprite(VGA_PIPELINE_POS.x + 4, pipe_y, *current_theme->sprite_empty_square);
        vga_draw_pipe_at_pixel(VGA_PIPELINE_POS.x + 4, pipe_y, pl->items[pipeline_index].type);
    }

    vga_draw_sprite(VGA_PIPELINE_POS.x, VGA_PIPELINE_POS.y, *current_theme->sprite_pipeline_frame_top_pipe);

    pipeline_animation_phase++;

    if(pipeline_animation_phase > 10) {
        pipeline_animation_phase = 0;
    }
}

//Drop down animation
//Draws a black rectangle in the bottom square and triggers the animation
void vga_refresh_pipeline() {
    vga_draw_rect(VGA_PIPELINE_POS.x + 4, VGA_PIPELINE_POS.y + 96, VGA_PIPELINE_POS.x + 24, VGA_PIPELINE_POS.y + 116, VGA_BLACK);
    pipeline_animation_phase = 1;
}


//Called every tick
void vga_draw_selector() {
    static int spin_delay_counter = 0; //static variable only defined one time and keeps its value through calls

    int x = VGA_GRID_POS.x + current_square.row * 20;
    int y = VGA_GRID_POS.y + current_square.col * 20;

    switch(selector_animation_phase) {
            case 0:
                vga_draw_sprite(x, y, *current_theme->sprite_selector_0);
                break;
            case 1: 
                vga_draw_sprite(x, y, *current_theme->sprite_selector_1);
                break;
            case 2: 
                vga_draw_sprite(x, y, *current_theme->sprite_selector_2);
                break;
            case 3: 
                vga_draw_sprite(x, y, *current_theme->sprite_selector_3);
                break;    
    }

    spin_delay_counter++;

    if(spin_delay_counter >= SELECTOR_SPIN_SPEED) {

        spin_delay_counter = 0;
        selector_animation_phase++;

        if(selector_animation_phase > 3) {
            selector_animation_phase = 0;
        }
    }
}

void vga_draw_explosion() {
    static int phase_delay_counter = 0;

    if(explosion_animation_phase == 0) {
        phase_delay_counter = 0;
        return;
    }

    int x = VGA_GRID_POS.x + current_square.row * 20;
    int y = VGA_GRID_POS.y + current_square.col * 20;

    vga_draw_grid_square(current_square.row, current_square.col);

    switch(explosion_animation_phase) {
        case 1:
            vga_draw_sprite(x, y, *current_theme->sprite_explosion_1);
            break;
        case 2: 
            vga_draw_sprite(x, y, *current_theme->sprite_explosion_2);
            break;
        case 3: 
            vga_draw_sprite(x, y, *current_theme->sprite_explosion_3);
            break;
        case 4: 
            vga_draw_sprite(x, y, *current_theme->sprite_explosion_4);
            break;   
    }

    phase_delay_counter++;
    if(phase_delay_counter >= 2) { //2 tick delay between phases
        phase_delay_counter = 0;
        explosion_animation_phase++;

        if(explosion_animation_phase > 4) {
            vga_draw_grid_square(current_square.row, current_square.col);
            explosion_animation_phase = 0;
        }
    }
}

//May need to be revised later for cleaner design, will now probably overwrite edges of pipes and fluid
void vga_clear_selector() {
    int x = VGA_GRID_POS.x + current_square.row * 20;
    int y = VGA_GRID_POS.y + current_square.col * 20;

    vga_draw_rect(x, y, x + 20, y + 1, VGA_BLACK);
    vga_draw_rect(x, y + 19, x + 20, y + 20, VGA_BLACK);
    vga_draw_rect(x, y, x + 1, y + 20, VGA_BLACK);
    vga_draw_rect(x + 19, y, x + 20, y + 20, VGA_BLACK);
}


void vga_draw_flow_delay_bar() {
    vga_draw_sprite(VGA_GRID_POS.x + 203, VGA_GRID_POS.y - 4, *current_theme->sprite_flow_delay_bar);
}

//The delay bar har 132 pixels/steps to tick down
void vga_decrease_flow_delay_bar(int steps) {
    //The blue progress bar inside goes from x=4 through x=9 and y=7 through y=140 (inside the sprite)
    vga_draw_rect(VGA_GRID_POS.x + 207, VGA_GRID_POS.y + 3, VGA_GRID_POS.x + 214, VGA_GRID_POS.y + 5 + steps, 0x80);
}

void vga_draw_fluid(Pipe current_pipe) {
    
    int x = VGA_GRID_POS.x + (fluid.pos.row * 20);
    int y = VGA_GRID_POS.y + (fluid.pos.col * 20);

    int inflow_side = get_opposite_dir(fluid.outflow_direction);

    switch(current_pipe.type) {
        case PIPE_CORNER_UL: //Corner animations generated with AI-assistance due to it being boiler-plate level
            int p = (inflow_side == OPENING_UP) ? fluid.flow_phase : (13 - fluid.flow_phase);
            if (p < 3) {
                vga_draw_rect(x + 8, y + p, x + 12, y + p + 1, current_theme->fluid_color);
            } else if (p < 5) {
                vga_draw_rect(x + 7, y + p, x + 11, y + p + 1, current_theme->fluid_color);
            } else if (p == 5) {
                vga_draw_rect(x + 6, y + 5, x + 11, y + 6, current_theme->fluid_color);
            } else if (p == 6) {
                vga_draw_rect(x + 5, y + 6, x + 10, y + 7, current_theme->fluid_color);
            } else if (p == 7) {
                vga_draw_rect(x + 5, y + 7, x + 9, y + 8, current_theme->fluid_color);
                vga_draw_rect(x + 6, y + 8, x + 8, y + 9, current_theme->fluid_color);
            } else if (p == 8) {
                vga_draw_rect(x + 3, y + 7, x + 5, y + 8, current_theme->fluid_color);
                vga_draw_rect(x + 4, y + 8, x + 6, y + 9, current_theme->fluid_color);
                vga_draw_rect(x + 4, y + 9, x + 7, y + 10, current_theme->fluid_color);
            } else if (p == 9) {
                vga_draw_rect(x + 4, y + 10, x + 6, y + 11, current_theme->fluid_color);
            } else if (p == 10) {
                vga_draw_rect(x + 3, y + 8, x + 4, y + 11, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 13 - p, y + 8, x + 14 - p, y + 12, current_theme->fluid_color);
            }
            break;
        case PIPE_CORNER_UR: 
            p = (inflow_side == OPENING_UP) ? fluid.flow_phase : (13 - fluid.flow_phase);
            if (p < 3) {
                vga_draw_rect(x + 8, y + p, x + 12, y + p + 1, current_theme->fluid_color);
            } else if (p < 5) {
                vga_draw_rect(x + 9, y + p, x + 13, y + p + 1, current_theme->fluid_color);
            } else if (p == 5) {
                vga_draw_rect(x + 9, y + 5, x + 14, y + 6, current_theme->fluid_color);
            } else if (p == 6) {
                vga_draw_rect(x + 10, y + 6, x + 15, y + 7, current_theme->fluid_color);
            } else if (p == 7) {
                vga_draw_rect(x + 11, y + 7, x + 15, y + 8, current_theme->fluid_color);
                vga_draw_rect(x + 12, y + 8, x + 14, y + 9, current_theme->fluid_color);
            } else if (p == 8) {
                vga_draw_rect(x + 15, y + 7, x + 17, y + 8, current_theme->fluid_color);
                vga_draw_rect(x + 14, y + 8, x + 16, y + 9, current_theme->fluid_color);
                vga_draw_rect(x + 13, y + 9, x + 16, y + 10, current_theme->fluid_color);
            } else if (p == 9) {
                vga_draw_rect(x + 14, y + 10, x + 16, y + 11, current_theme->fluid_color);
            } else if (p == 10) {
                vga_draw_rect(x + 16, y + 8, x + 17, y + 11, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 6 + p, y + 8, x + 7 + p, y + 12, current_theme->fluid_color);
            }
            break;
        case PIPE_CORNER_DL: 
            p = (inflow_side == OPENING_DOWN) ? fluid.flow_phase : (13 - fluid.flow_phase);
            if (p < 3) {
                vga_draw_rect(x + 8, y + 19 - p, x + 12, y + 20 - p, current_theme->fluid_color);
            } else if (p < 5) {
                vga_draw_rect(x + 7, y + 19 - p, x + 11, y + 20 - p, current_theme->fluid_color);
            } else if (p == 5) {
                vga_draw_rect(x + 6, y + 14, x + 11, y + 15, current_theme->fluid_color);
            } else if (p == 6) {
                vga_draw_rect(x + 5, y + 13, x + 10, y + 14, current_theme->fluid_color);
            } else if (p == 7) {
                vga_draw_rect(x + 5, y + 12, x + 9, y + 13, current_theme->fluid_color);
                vga_draw_rect(x + 6, y + 11, x + 8, y + 12, current_theme->fluid_color);
            } else if (p == 8) {
                vga_draw_rect(x + 3, y + 12, x + 5, y + 13, current_theme->fluid_color);
                vga_draw_rect(x + 4, y + 11, x + 6, y + 12, current_theme->fluid_color);
                vga_draw_rect(x + 4, y + 10, x + 7, y + 11, current_theme->fluid_color);
            } else if (p == 9) {
                vga_draw_rect(x + 4, y + 9, x + 6, y + 10, current_theme->fluid_color);
            } else if (p == 10) {
                vga_draw_rect(x + 3, y + 9, x + 4, y + 12, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 13 - p, y + 8, x + 14 - p, y + 12, current_theme->fluid_color);
            }    
            break;
        case PIPE_CORNER_DR:
            p = (inflow_side == OPENING_DOWN) ? fluid.flow_phase : (13 - fluid.flow_phase);
            if (p < 3) {
                vga_draw_rect(x + 8, y + 19 - p, x + 12, y + 20 - p, current_theme->fluid_color);
            } else if (p < 5) {
                vga_draw_rect(x + 9, y + 19 - p, x + 13, y + 20 - p, current_theme->fluid_color);
            } else if (p == 5) {
                vga_draw_rect(x + 9, y + 14, x + 14, y + 15, current_theme->fluid_color);
            } else if (p == 6) {
                vga_draw_rect(x + 10, y + 13, x + 15, y + 14, current_theme->fluid_color);
            } else if (p == 7) {
                vga_draw_rect(x + 11, y + 12, x + 15, y + 13, current_theme->fluid_color);
                vga_draw_rect(x + 12, y + 11, x + 14, y + 12, current_theme->fluid_color);
            } else if (p == 8) {
                vga_draw_rect(x + 15, y + 12, x + 17, y + 13, current_theme->fluid_color);
                vga_draw_rect(x + 14, y + 11, x + 16, y + 12, current_theme->fluid_color);
                vga_draw_rect(x + 13, y + 10, x + 16, y + 11, current_theme->fluid_color);
            } else if (p == 9) {
                vga_draw_rect(x + 14, y + 9, x + 16, y + 10, current_theme->fluid_color);
            } else if (p == 10) {
                vga_draw_rect(x + 16, y + 9, x + 17, y + 12, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 6 + p, y + 8, x + 7 + p, y + 12, current_theme->fluid_color);
            }
            break;
        case PIPE_VERTICAL: 
            if (inflow_side == OPENING_UP) {
                vga_draw_rect(x + 8, y + fluid.flow_phase, x + 12, y + fluid.flow_phase + 1, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 8, y + 19 - fluid.flow_phase, x + 12, y + 19 - fluid.flow_phase + 1, current_theme->fluid_color);
            }
            break;
        case PIPE_HORIZONTAL: 
            if (inflow_side == OPENING_LEFT) {
                vga_draw_rect(x + fluid.flow_phase, y + 8, x + fluid.flow_phase + 1, y + 12, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 19 - fluid.flow_phase, y + 8, x + 19 - fluid.flow_phase + 1, y + 12, current_theme->fluid_color);
            }
            break;
        case PIPE_CROSSING: 
            if (inflow_side == OPENING_UP) {
                vga_draw_rect(x + 8, y + fluid.flow_phase, x + 12, y + fluid.flow_phase + 1, current_theme->fluid_color);
            } else if (inflow_side == OPENING_DOWN) {
                vga_draw_rect(x + 8, y + 19 - fluid.flow_phase, x + 12, y + 19 - fluid.flow_phase + 1, current_theme->fluid_color);
            } else if (inflow_side == OPENING_LEFT) {
                vga_draw_rect(x + fluid.flow_phase, y + 8, x + fluid.flow_phase + 1, y + 12, current_theme->fluid_color);
            } else {
                vga_draw_rect(x + 19 - fluid.flow_phase, y + 8, x + 19 - fluid.flow_phase + 1, y + 12, current_theme->fluid_color);
            }
            break;  
        case OPENING_UP: //Starting point UP
            vga_draw_rect(x + 8, y + 5 - fluid.flow_phase, x + 12, y + 6 - fluid.flow_phase, current_theme->fluid_color);
            break;
        case OPENING_RIGHT: //Starting point RIGHT
            vga_draw_rect(x + 14 + fluid.flow_phase, y + 8, x + 15 + fluid.flow_phase, y + 12, current_theme->fluid_color);
            break;
        case OPENING_DOWN: //Starting point DOWN
            vga_draw_rect(x + 8, y + 14 + fluid.flow_phase, x + 12, y + 15 + fluid.flow_phase, current_theme->fluid_color);
            break; 
        case OPENING_LEFT: //Starting point LEFT
            vga_draw_rect(x + 5 - fluid.flow_phase, y + 8, x + 6 - fluid.flow_phase, y + 12, current_theme->fluid_color);
            break;     
    }

}

//Draws random noise of pixels between replacing a pipe
void vga_draw_replace_animation(int m, int n) {
    int x = VGA_GRID_POS.x + m * 20;
    int y = VGA_GRID_POS.y + n * 20;

    vga_draw_grid_square(m, n);

    for(int i = 0; i < 20; i++) {
        for(int j = 0; j < 20; j++) {
            vga_set_pixel(x + i, y + j, current_theme->anim_colors[get_random_int() % 5]);
        }
    }
}

void vga_fluid_spill(int m, int n, int direction) {
    
}


void vga_draw_game_over_screen() {
    vga_fill_screen(VGA_BLACK);
    vga_draw_sprite(89, 85, sprite_gameover_text);
    vga_draw_sprite(102, 117, sprite_gameover_subtext);
}

void vga_draw_completed_level_screen() {
    vga_fill_screen(VGA_BLACK);
    vga_draw_sprite(72, 85, sprite_lvlcomplete_text);
    vga_draw_sprite(102, 117, sprite_lvlcomplete_subtext);
}


void vga_draw_main_menu() {
    vga_draw_sprite(0, 0, *current_theme->sprite_main_menu);
}

void vga_flash_points(int points, unsigned char color) {
    static int flash_delay_counter = 0;

    if(flash_delay_counter > POINTS_FLASH_DELAY) {
        flash_delay_counter = 0;
        if(point_text_animation_phase == 0) {
            vga_draw_sprite(118, 146, sprite_points_text);
            vga_draw_number(points, 174, 146, color);
            point_text_animation_phase = 1;
        } else {
            vga_draw_rect(118, 146, 208, 156, VGA_BLACK);
            point_text_animation_phase = 0;
        }
    }

    flash_delay_counter++;

}
