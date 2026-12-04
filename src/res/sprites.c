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

    { //Second theme
        .level = 2,
        .fluid_color = 0x17,
        .sprite_empty_square = &t2_sprite_empty_square,
        .sprite_broken_square = &t2_sprite_broken_square,
        .sprite_pipe_corner_ul = &t2_sprite_pipe_corner_ul,
        .sprite_pipe_corner_ur = &t2_sprite_pipe_corner_ur,
        .sprite_pipe_corner_dl = &t2_sprite_pipe_corner_dl,
        .sprite_pipe_corner_dr = &t2_sprite_pipe_corner_dr,
        .sprite_pipe_vertical = &t2_sprite_pipe_vertical,
        .sprite_pipe_horizontal = &t2_sprite_pipe_horizontal,
        .sprite_pipe_crossing = &t2_sprite_pipe_crossing,
        .sprite_start_pipe_down = &t2_sprite_start_pipe_down,
        .sprite_start_pipe_up = &t2_sprite_start_pipe_up,
        .sprite_start_pipe_right = &t2_sprite_start_pipe_right,
        .sprite_start_pipe_left = &t2_sprite_start_pipe_left,
        .sprite_selector_0 = &t2_sprite_selector_0,
        .sprite_selector_1 = &t2_sprite_selector_1,
        .sprite_selector_2 = &t2_sprite_selector_2,
        .sprite_selector_3 = &t2_sprite_selector_3,
        .sprite_explosion_1 = &t2_sprite_explosion_1,
        .sprite_explosion_2 = &t2_sprite_explosion_2,
        .sprite_explosion_3 = &t2_sprite_explosion_3,
        .sprite_explosion_4 = &t2_sprite_explosion_4,
        .sprite_pipeline_frame_left = &t2_sprite_pipeline_frame_left,
        .sprite_pipeline_frame_right = &t2_sprite_pipeline_frame_right,
        .sprite_pipeline_frame_bottom = &t2_sprite_pipeline_frame_bottom,
        .sprite_pipeline_frame_top_pipe = &t2_sprite_pipeline_frame_top_pipe,
        .sprite_grid_frame_top = &t2_sprite_grid_frame_top,
        .sprite_grid_frame_bottom = &t2_sprite_grid_frame_bottom,
        .sprite_grid_frame_left = &t2_sprite_grid_frame_left,
        .sprite_grid_frame_right = &t2_sprite_grid_frame_right,
        .sprite_flow_delay_bar = &t2_sprite_flow_delay_bar,
        .sprite_point_bar = &t2_sprite_point_bar,
        .sprite_start_text = &t2_sprite_start_text,
        .sprite_game_bg = &t2_sprite_game_bg,
        .sprite_main_menu = &t2_sprite_main_menu
    },

    { //Third theme
        .level = 3,
        .fluid_color = 0x1B,
        .sprite_empty_square = &t3_sprite_empty_square,
        .sprite_broken_square = &t3_sprite_broken_square,
        .sprite_pipe_corner_ul = &t3_sprite_pipe_corner_ul,
        .sprite_pipe_corner_ur = &t3_sprite_pipe_corner_ur,
        .sprite_pipe_corner_dl = &t3_sprite_pipe_corner_dl,
        .sprite_pipe_corner_dr = &t3_sprite_pipe_corner_dr,
        .sprite_pipe_vertical = &t3_sprite_pipe_vertical,
        .sprite_pipe_horizontal = &t3_sprite_pipe_horizontal,
        .sprite_pipe_crossing = &t3_sprite_pipe_crossing,
        .sprite_start_pipe_down = &t3_sprite_start_pipe_down,
        .sprite_start_pipe_up = &t3_sprite_start_pipe_up,
        .sprite_start_pipe_right = &t3_sprite_start_pipe_right,
        .sprite_start_pipe_left = &t3_sprite_start_pipe_left,
        .sprite_selector_0 = &t3_sprite_selector_0,
        .sprite_selector_1 = &t3_sprite_selector_1,
        .sprite_selector_2 = &t3_sprite_selector_2,
        .sprite_selector_3 = &t3_sprite_selector_3,
        .sprite_explosion_1 = &t3_sprite_explosion_1,
        .sprite_explosion_2 = &t3_sprite_explosion_2,
        .sprite_explosion_3 = &t3_sprite_explosion_3,
        .sprite_explosion_4 = &t3_sprite_explosion_4,
        .sprite_pipeline_frame_left = &t3_sprite_pipeline_frame_left,
        .sprite_pipeline_frame_right = &t3_sprite_pipeline_frame_right,
        .sprite_pipeline_frame_bottom = &t3_sprite_pipeline_frame_bottom,
        .sprite_pipeline_frame_top_pipe = &t3_sprite_pipeline_frame_top_pipe,
        .sprite_grid_frame_top = &t3_sprite_grid_frame_top,
        .sprite_grid_frame_bottom = &t3_sprite_grid_frame_bottom,
        .sprite_grid_frame_left = &t3_sprite_grid_frame_left,
        .sprite_grid_frame_right = &t3_sprite_grid_frame_right,
        .sprite_flow_delay_bar = &t3_sprite_flow_delay_bar,
        .sprite_point_bar = &t3_sprite_point_bar,
        .sprite_start_text = &t3_sprite_start_text,
        .sprite_game_bg = &t3_sprite_game_bg,
        .sprite_main_menu = &t3_sprite_main_menu
    },

    { //Fourth theme
        .level = 4,
        .fluid_color = 0x1C,
        .sprite_empty_square = &t4_sprite_empty_square,
        .sprite_broken_square = &t4_sprite_broken_square,
        .sprite_pipe_corner_ul = &t4_sprite_pipe_corner_ul,
        .sprite_pipe_corner_ur = &t4_sprite_pipe_corner_ur,
        .sprite_pipe_corner_dl = &t4_sprite_pipe_corner_dl,
        .sprite_pipe_corner_dr = &t4_sprite_pipe_corner_dr,
        .sprite_pipe_vertical = &t4_sprite_pipe_vertical,
        .sprite_pipe_horizontal = &t4_sprite_pipe_horizontal,
        .sprite_pipe_crossing = &t4_sprite_pipe_crossing,
        .sprite_start_pipe_down = &t4_sprite_start_pipe_down,
        .sprite_start_pipe_up = &t4_sprite_start_pipe_up,
        .sprite_start_pipe_right = &t4_sprite_start_pipe_right,
        .sprite_start_pipe_left = &t4_sprite_start_pipe_left,
        .sprite_selector_0 = &t4_sprite_selector_0,
        .sprite_selector_1 = &t4_sprite_selector_1,
        .sprite_selector_2 = &t4_sprite_selector_2,
        .sprite_selector_3 = &t4_sprite_selector_3,
        .sprite_explosion_1 = &t4_sprite_explosion_1,
        .sprite_explosion_2 = &t4_sprite_explosion_2,
        .sprite_explosion_3 = &t4_sprite_explosion_3,
        .sprite_explosion_4 = &t4_sprite_explosion_4,
        .sprite_pipeline_frame_left = &t4_sprite_pipeline_frame_left,
        .sprite_pipeline_frame_right = &t4_sprite_pipeline_frame_right,
        .sprite_pipeline_frame_bottom = &t4_sprite_pipeline_frame_bottom,
        .sprite_pipeline_frame_top_pipe = &t4_sprite_pipeline_frame_top_pipe,
        .sprite_grid_frame_top = &t4_sprite_grid_frame_top,
        .sprite_grid_frame_bottom = &t4_sprite_grid_frame_bottom,
        .sprite_grid_frame_left = &t4_sprite_grid_frame_left,
        .sprite_grid_frame_right = &t4_sprite_grid_frame_right,
        .sprite_flow_delay_bar = &t4_sprite_flow_delay_bar,
        .sprite_point_bar = &t4_sprite_point_bar,
        .sprite_start_text = &t4_sprite_start_text,
        .sprite_game_bg = &t4_sprite_game_bg,
        .sprite_main_menu = &t4_sprite_main_menu
    },

    { //Fifth theme
        .level = 5,
        .fluid_color = 0xE4,
        .sprite_empty_square = &t5_sprite_empty_square,
        .sprite_broken_square = &t5_sprite_broken_square,
        .sprite_pipe_corner_ul = &t5_sprite_pipe_corner_ul,
        .sprite_pipe_corner_ur = &t5_sprite_pipe_corner_ur,
        .sprite_pipe_corner_dl = &t5_sprite_pipe_corner_dl,
        .sprite_pipe_corner_dr = &t5_sprite_pipe_corner_dr,
        .sprite_pipe_vertical = &t5_sprite_pipe_vertical,
        .sprite_pipe_horizontal = &t5_sprite_pipe_horizontal,
        .sprite_pipe_crossing = &t5_sprite_pipe_crossing,
        .sprite_start_pipe_down = &t5_sprite_start_pipe_down,
        .sprite_start_pipe_up = &t5_sprite_start_pipe_up,
        .sprite_start_pipe_right = &t5_sprite_start_pipe_right,
        .sprite_start_pipe_left = &t5_sprite_start_pipe_left,
        .sprite_selector_0 = &t5_sprite_selector_0,
        .sprite_selector_1 = &t5_sprite_selector_1,
        .sprite_selector_2 = &t5_sprite_selector_2,
        .sprite_selector_3 = &t5_sprite_selector_3,
        .sprite_explosion_1 = &t5_sprite_explosion_1,
        .sprite_explosion_2 = &t5_sprite_explosion_2,
        .sprite_explosion_3 = &t5_sprite_explosion_3,
        .sprite_explosion_4 = &t5_sprite_explosion_4,
        .sprite_pipeline_frame_left = &t5_sprite_pipeline_frame_left,
        .sprite_pipeline_frame_right = &t5_sprite_pipeline_frame_right,
        .sprite_pipeline_frame_bottom = &t5_sprite_pipeline_frame_bottom,
        .sprite_pipeline_frame_top_pipe = &t5_sprite_pipeline_frame_top_pipe,
        .sprite_grid_frame_top = &t5_sprite_grid_frame_top,
        .sprite_grid_frame_bottom = &t5_sprite_grid_frame_bottom,
        .sprite_grid_frame_left = &t5_sprite_grid_frame_left,
        .sprite_grid_frame_right = &t5_sprite_grid_frame_right,
        .sprite_flow_delay_bar = &t5_sprite_flow_delay_bar,
        .sprite_point_bar = &t5_sprite_point_bar,
        .sprite_start_text = &t5_sprite_start_text,
        .sprite_game_bg = &t5_sprite_game_bg,
        .sprite_main_menu = &t5_sprite_main_menu
    }
};

/* Texts that look the same in every theme */
const Sprite sprite_gameover_text = { t1_pixels_gameover_text, 143, 22 };
const Sprite sprite_gameover_subtext = { t1_pixels_gameover_subtext, 112, 19 };
const Sprite sprite_lvlcomplete_text = { t1_pixels_lvlcomplete_text, 176, 22 };
const Sprite sprite_lvlcomplete_subtext = { t1_pixels_lvlcomplete_subtext, 112, 19 };
//const Sprite sprite_points_text = {pixels_points_text, 0, 0};