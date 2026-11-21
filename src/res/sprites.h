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

extern Sprite sprite_empty_square;
extern Sprite sprite_pipe_corner_ul;
extern Sprite sprite_pipe_corner_ur;
extern Sprite sprite_pipe_corner_dl;
extern Sprite sprite_pipe_corner_dr;



#endif