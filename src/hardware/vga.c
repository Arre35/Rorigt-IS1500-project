/* vga.c
   Arvid Björne
*/

#include "vga.h"
#include "../res/sprites.h"
#include "../game/game.h"

//Pointer to screenbuffer. 320 x 240 pixels
static volatile unsigned char *const screenbuffer = (volatile unsigned char*) 0x08000000; 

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


//Draw a sprite, which is represented as a sequence of pixels. x,y is top-left corner
void vga_draw_sprite(int x, int y, Sprite sprite) {
    for(int  y0 = 0; y0 < sprite.height; y0++) {
        for(int x0 = 0; x0 < sprite.width; x0++) {

            unsigned char current_pixel_color = sprite.pixels_arr[y0 * sprite.width + x0];

            if(current_pixel_color != VGA_TRANSPARENT) {

                vga_set_pixel(x + x0, y + y0, current_pixel_color);
            }  
        }
    } 
}

//Draws a grid of empty boxes. Starting from top left corner VGA_GRID_POS. Grid has (m x n) boxes. Standard game is 10x7
//Also places the starting point pipe
void vga_draw_grid(int m, int n) {
    for(int j = 0; j < n; j++) {
        for(int i = 0; i < m; i++) {
            vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, sprite_empty_square);

            //Starting point pipe
            if(fluid.pos.row == j && fluid.pos.col == i) {
                switch(fluid.outflow_direction) {
                    case 0b0001: //Up
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, sprite_start_pipe_up);
                        break;
                    case 0b0010: //Right
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, sprite_start_pipe_right);
                        break;
                    case 0b0100: //Down
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, sprite_start_pipe_down);
                        break;
                    case 0b1000: //Left
                        vga_draw_sprite(i * 20 + VGA_GRID_POS.x, j * 20 + VGA_GRID_POS.y, sprite_start_pipe_left);
                        break;
                }
            }
        }
    }
}

void vga_draw_pipeline_frame() {
    vga_draw_sprite(VGA_PIPELINE_POS.x, VGA_PIPELINE_POS.y, sprite_pipeline_frame_left);
    vga_draw_sprite(VGA_PIPELINE_POS.x + 24, VGA_PIPELINE_POS.y, sprite_pipeline_frame_right);
    vga_draw_sprite(VGA_PIPELINE_POS.x + 4, VGA_PIPELINE_POS.y + 100, sprite_pipeline_frame_bottom);
}

void vga_draw_pipeline() {

}

//Drop down animation
void vga_refresh_pipeline() {
    
}

//(m,n) are the grid square coordinates, not pixels
void vga_draw_pipe(int m, int n, Pipetype pipe_type) {
    switch(pipe_type) {
        case PIPE_CORNER_UL:
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_corner_ul);
            break;
        case PIPE_CORNER_UR: 
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_corner_ur);
            break;
        case PIPE_CORNER_DL: 
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_corner_dl);
            break;
        case PIPE_CORNER_DR: 
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_corner_dr);
            break;
        case PIPE_VERTICAL: 
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_vertical);
            break;
        case PIPE_HORIZONTAL: 
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_horizontal);
            break;
        case PIPE_CROSSING: 
            vga_draw_sprite(VGA_GRID_POS.x + m * 20, VGA_GRID_POS.y + n * 20, sprite_pipe_crossing);
            break;
    }
}


//TBC
void vga_draw_main_menu();
