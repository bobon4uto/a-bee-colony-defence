#ifdef    DEFINE_IMPLEMENTATION
#define RELATIVE_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _RELATIVE_H_
#define    _RELATIVE_H_
// relative interface
#include "rayinc.h"
#include "noutil.h"

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :frel
Rectangle rel_rec(float left, float top, float right, float bottom);
Rectangle rel_keep(Rectangle srcrec, Rectangle dstrec);
Rectangle rec_dig_in(Rectangle rec, float to_dig );
Rectangle rec_dig_in_x(Rectangle rec, float to_dig );
Rectangle rec_set_height_keep_bottom_position(Rectangle rec, float h);
Rectangle rec_split_x_get_i(Rectangle rec, u amount, u i);
Rectangle rec_split_y_get_i(Rectangle rec, u amount, u i);



#ifdef      RELATIVE_IMPLEMENTATION
// relative implementation
#include "config.h"
#include "memath.h"

// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :irel
Rectangle rel_rec(float left, float top, float right, float bottom) {
  float mapped_left   = float_map(  left, float_range(0,1), float_range(0,SCREEN_LEN_X));
  float mapped_top    = float_map(   top, float_range(0,1), float_range(0,SCREEN_LEN_Y));
  float mapped_right  = float_map( right, float_range(0,1), float_range(0,SCREEN_LEN_X));
  float mapped_bottom = float_map(bottom, float_range(0,1), float_range(0,SCREEN_LEN_Y));

  Rectangle ret = (Rectangle) {
    .x      = mapped_left,
    .y      = mapped_top,
    .width  = mapped_right-mapped_left,
    .height = mapped_bottom-mapped_top,
  };
  return ret;
}
/// the result rec will always be the size of srcrec centered at dstrec
Rectangle rel_keep(Rectangle srcrec, Rectangle dstrec) {
  float xdiff = dstrec.width - srcrec.width;
  float ydiff = dstrec.height - srcrec.height;
  return (Rectangle){
    .x = dstrec.x + xdiff/2,
    .y = dstrec.y + ydiff/2,
    .width  = dstrec.width  - xdiff,
    .height = dstrec.height - ydiff,
  };
}
Rectangle rec_dig_in_x(Rectangle rec, float to_dig ) {
  float xdiff = rec.width * to_dig;
  return (Rectangle){
    .x = rec.x + xdiff/2,
    .y = rec.y,
    .width  = rec.width  - xdiff,
    .height = rec.height
  };
}
Rectangle rec_dig_in(Rectangle rec, float to_dig ) {
  float xdiff = rec.width * to_dig;
  float ydiff = rec.height * to_dig;
  return (Rectangle){
    .x = rec.x + xdiff/2,
    .y = rec.y + ydiff/2,
    .width  = rec.width  - xdiff,
    .height = rec.height - ydiff,
  };
}
Rectangle rec_set_height_keep_bottom_position(Rectangle rec, float h) {
  Rectangle res = rec;
  float h_diff = rec.height - h;
  res.height = rec.height - h_diff;
  res.y = rec.y+h_diff;
  return res;
}
Rectangle rec_split_y_get_i(Rectangle rec, u amount, u i) {
  float part_h = rec.height/u_to_f(amount);
  return (Rectangle) {
    rec.x,
    rec.y+part_h*i,
    rec.width,
    part_h,
  };
}
Rectangle rec_split_x_get_i(Rectangle rec, u amount, u i) {
  float part_w = rec.width/u_to_f(amount);
  return (Rectangle) {
    rec.x+part_w*i,
    rec.y,
    part_w,
    rec.height,
  };
}



#endif   // RELATIVE_IMPLEMENTATION
#endif   //_RELATIVE_H_

