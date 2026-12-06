/* sprites.h
   Arvid Björne & Theodor Poli
*/

#ifndef SPRITES_H
#define SPRITES_H

#define SPRITE_TRANSPARENT 0xE3

typedef struct {
   const unsigned char *pixels_arr;   /* const: the pixel arrays are const */
   int width;
   int height;
} Sprite;

typedef struct {
   int level;
   unsigned char fluid_color;
   unsigned char anim_colors[5];
   Sprite *sprite_empty_square;
   Sprite *sprite_broken_square;
   Sprite *sprite_pipe_corner_ul;
   Sprite *sprite_pipe_corner_ur;
   Sprite *sprite_pipe_corner_dl;
   Sprite *sprite_pipe_corner_dr;
   Sprite *sprite_pipe_vertical;
   Sprite *sprite_pipe_horizontal;
   Sprite *sprite_pipe_crossing;
   Sprite *sprite_start_pipe_down;
   Sprite *sprite_start_pipe_up;
   Sprite *sprite_start_pipe_right;
   Sprite *sprite_start_pipe_left;
   Sprite *sprite_selector_0;
   Sprite *sprite_selector_1;
   Sprite *sprite_selector_2;
   Sprite *sprite_selector_3;
   Sprite *sprite_explosion_1;
   Sprite *sprite_explosion_2;
   Sprite *sprite_explosion_3;
   Sprite *sprite_explosion_4;
   Sprite *sprite_pipeline_frame_left;
   Sprite *sprite_pipeline_frame_right;
   Sprite *sprite_pipeline_frame_bottom;
   Sprite *sprite_pipeline_frame_top_pipe;
   Sprite *sprite_grid_frame_top;
   Sprite *sprite_grid_frame_bottom;
   Sprite *sprite_grid_frame_left;
   Sprite *sprite_grid_frame_right;
   Sprite *sprite_flow_delay_bar;
   Sprite *sprite_point_bar;
   Sprite *sprite_start_text;
   Sprite *sprite_game_bg;
   Sprite *sprite_main_menu;
} Theme;

/* themes[0] = level 1 ... themes[4] = level 5 */
extern const Theme themes[5];

/* Texts that look the same in every theme */
extern const Sprite sprite_gameover_text;
extern const Sprite sprite_gameover_subtext;
extern const Sprite sprite_lvlcomplete_text;
extern const Sprite sprite_lvlcomplete_subtext;
extern const Sprite sprite_points_text;

#endif