/* sprites.c
   Arvid Björne
   Contains all initializations of data for sprites. Used AI to help with generating the graphic design
   
*/

#include "sprites.h"
#include "theme_one.h"
#include "theme_two.h"
#include "theme_three.h"
#include "theme_four.h"
#include "theme_five.h"


const Theme themes[5] = {
    { //First theme
        .level = 1,
        .fluid_color = 0xFC,
        .sprite_empty_square = &t1_sprite_empty_square,
        .sprite_broken_square = &t1_sprite_broken_square,

        .sprite_pipe_corner_ul = &t1_sprite_pipe_corner_ul,
        .sprite_pipe_corner_ur = &t1_sprite_pipe_corner_ur,
        .sprite_pipe_corner_dl = &t1_sprite_pipe_corner_dl,
        .sprite_pipe_corner_dr = &t1_sprite_pipe_corner_dr,
        .sprite_pipe_vertical = &t1_sprite_pipe_vertical,
        .sprite_pipe_horizontal = &t1_sprite_pipe_horizontal, 
        .sprite_pipe_crossing = &t1_sprite_pipe_crossing,

        .sprite_start_pipe_down = &t1_sprite_start_pipe_down,
        .sprite_start_pipe_up = &t1_sprite_start_pipe_up,
        .sprite_start_pipe_right = &t1_sprite_start_pipe_right,
        .sprite_start_pipe_left = &t1_sprite_start_pipe_left,

        .sprite_selector_0 = &t1_sprite_selector_0,
        .sprite_selector_1 = &t1_sprite_selector_1,
        .sprite_selector_2 = &t1_sprite_selector_2,
        .sprite_selector_3 = &t1_sprite_selector_3,

        .sprite_explosion_1 = &t1_sprite_explosion_1,
        .sprite_explosion_2 = &t1_sprite_explosion_2,
        .sprite_explosion_3 = &t1_sprite_explosion_3,
        .sprite_explosion_4 = &t1_sprite_explosion_4,

        .sprite_pipeline_frame_left = &t1_sprite_pipeline_frame_left,
        .sprite_pipeline_frame_right = &t1_sprite_pipeline_frame_right,
        .sprite_pipeline_frame_bottom = &t1_sprite_pipeline_frame_bottom,
        .sprite_pipeline_frame_top_pipe = &t1_sprite_pipeline_frame_top_pipe,

        .sprite_grid_frame_top = &t1_sprite_grid_frame_top,
        .sprite_grid_frame_bottom = &t1_sprite_grid_frame_bottom,
        .sprite_grid_frame_left = &t1_sprite_grid_frame_left,
        .sprite_grid_frame_right = &t1_sprite_grid_frame_right,

        .sprite_flow_delay_bar = &t1_sprite_flow_delay_bar,
        .sprite_point_bar = &t1_sprite_point_bar,

        .sprite_game_bg = &t1_sprite_game_bg,
        .sprite_main_menu = &t1_sprite_main_menu
    },

}
