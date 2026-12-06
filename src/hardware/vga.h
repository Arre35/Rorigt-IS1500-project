/* vga.h
   Arvid Björne & Theodor Poli
*/

#ifndef VGA_H
#define VGA_H

#include "../res/sprites.h"
#include "../game/pipe.h"

#define VGA_WIDTH             320
#define VGA_HEIGHT            240

//Colors in 8-bit rgb format
#define VGA_TRANSPARENT       0xE3 //Used as a transparent pixel indicator
#define VGA_BLACK             0x00
#define VGA_BLUE              0x03
#define VGA_GREEN             0x1C
#define VGA_RED               0xE0
#define VGA_WHITE             0xFF

#define POINT_BAR_X       (VGA_GRID_POS.x - 4)
#define POINT_BAR_Y       (VGA_GRID_POS.y - 25)
#define POINT_TEXT_X      (POINT_BAR_X + 6)     /* "POINTS" label (52x10) */
#define POINT_TEXT_Y      (POINT_BAR_Y + 6)
#define POINT_NUMBER_X    (POINT_TEXT_X + 52 + 6)
#define POINT_NUMBER_Y    POINT_TEXT_Y
#define POINT_MAX_DIGITS  4

typedef struct {
    int x;
    int y; 
} Point;

#define VGA_PIPELINE_POS    (Point) {30, 0} //Exempel
#define VGA_GRID_POS        (Point) {80, 50} //Ex, Grid starts relative from top left corner of the top left inner square

#define VGA_MENU_START_POS  (Point) {104, 115} //Ex, Menu start text position
#define MENU_BG_COLOR  0x04   /* dark green behind the START text */

#define SELECTOR_SPIN_SPEED   5 //Amount of ticks between animation frames of the selector
#define POINTS_FLASH_DELAY    30

extern int pipeline_animation_phase;
extern int explosion_animation_phase;

void vga_fill_screen(unsigned char color);
void vga_set_pixel(int x, int y, unsigned char color);
unsigned char vga_get_pixel(int x, int y);
void vga_draw_rect(int x, int y, int u, int v, unsigned char color);
void vga_draw_sprite(int x, int y, Sprite sprite);
void vga_draw_grid_square(int m, int n);
void vga_draw_grid(int m, int n);
void vga_draw_standard_grid_frame();
void vga_draw_point_bar();
void vga_draw_point_bar_inner();
void vga_draw_pipe(int m, int n, Pipetype pipe_type);
void vga_draw_pipeline_frame();
void vga_draw_pipeline_inner(PipeLine *pl);
void vga_refresh_pipeline();
void vga_draw_selector();
void vga_draw_explosion();
void vga_clear_selector();
void vga_draw_flow_delay_bar();
void vga_draw_menu_start();
void vga_hide_start_text();
void vga_decrease_flow_delay_bar(int steps);
void vga_draw_main_menu();
void vga_draw_replace_animation(int m, int n);
void vga_draw_fluid(Pipe current_pipe);
void vga_fluid_spill(int m, int n, int direction);
void vga_draw_game_over_screen();
void vga_draw_completed_level_screen();
void vga_draw_background();
void vga_flash_points(int points, unsigned char color);
void vga_set_theme(const Theme *theme);

#endif