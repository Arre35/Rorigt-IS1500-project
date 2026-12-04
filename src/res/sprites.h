/* sprites.h
   Arvid Björne & Theodor Poli
*/

#ifndef SPRITES_H
#define SPRITES_H

typedef struct {
   unsigned char *pixels_arr;
   int width;
   int height;
} Sprite;

typedef struct {
   int level;
   unsigned char fluid_color;
   Sprite sprite_empty_square;
   Sprite sprite_broken_square;

   Sprite sprite_pipe_corner_ul;
   Sprite sprite_pipe_corner_ur;
   Sprite sprite_pipe_corner_dl;
   Sprite sprite_pipe_corner_dr;
   Sprite sprite_pipe_vertical;
   Sprite sprite_pipe_horizontal; 
   Sprite sprite_pipe_crossing;

   Sprite sprite_start_pipe_down;
   Sprite sprite_start_pipe_up;
   Sprite sprite_start_pipe_right;
   Sprite sprite_start_pipe_left;

   Sprite sprite_selector_0;
   Sprite sprite_selector_1;
   Sprite sprite_selector_2;
   Sprite sprite_selector_3;

   Sprite sprite_explosion_1;
   Sprite sprite_explosion_2;
   Sprite sprite_explosion_3;
   Sprite sprite_explosion_4;

   Sprite sprite_pipeline_frame_left;
   Sprite sprite_pipeline_frame_right;
   Sprite sprite_pipeline_frame_bottom;
   Sprite sprite_pipeline_frame_top_pipe;

   Sprite sprite_grid_frame_top;
   Sprite sprite_grid_frame_bottom;
   Sprite sprite_grid_frame_left;
   Sprite sprite_grid_frame_right;

   Sprite sprite_flow_delay_bar;
   Sprite sprite_point_bar;
} Theme;

extern Sprite sprite_start_text;

extern Sprite sprite_empty_square;
extern Sprite sprite_broken_square;

extern Sprite sprite_pipe_corner_ul;
extern Sprite sprite_pipe_corner_ur;
extern Sprite sprite_pipe_corner_dl;
extern Sprite sprite_pipe_corner_dr;
extern Sprite sprite_pipe_vertical;
extern Sprite sprite_pipe_horizontal; 
extern Sprite sprite_pipe_crossing;

extern Sprite sprite_start_pipe_down;
extern Sprite sprite_start_pipe_up;
extern Sprite sprite_start_pipe_right;
extern Sprite sprite_start_pipe_left;

extern Sprite sprite_selector_0;
extern Sprite sprite_selector_1;
extern Sprite sprite_selector_2;
extern Sprite sprite_selector_3;

extern Sprite sprite_explosion_1;
extern Sprite sprite_explosion_2;
extern Sprite sprite_explosion_3;
extern Sprite sprite_explosion_4;

extern Sprite sprite_pipeline_frame_left;
extern Sprite sprite_pipeline_frame_right;
extern Sprite sprite_pipeline_frame_bottom;
extern Sprite sprite_pipeline_frame_top_pipe;

extern Sprite sprite_grid_frame_top;
extern Sprite sprite_grid_frame_bottom;
extern Sprite sprite_grid_frame_left;
extern Sprite sprite_grid_frame_right;

extern Sprite sprite_flow_delay_bar;

extern Sprite sprite_point_bar;

extern Sprite sprite_gameover_text;
extern Sprite sprite_gameover_subtext;
extern Sprite sprite_lvlcomplete_text;
extern Sprite sprite_lvlcomplete_subtext;

extern Sprite sprite_main_menu_t1;

#endif