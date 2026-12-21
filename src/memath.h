#ifdef    DEFINE_IMPLEMENTATION
#define MEMATH_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _MEMATH_H_
#define    _MEMATH_H_
// memath interface
#include "rayinc.h"
#include "noutil.h"
// :macro
// #define SOMETHING 1

// :types
typedef struct sFloatRange { float start; float end; } FloatRange;


// :glob
// extern Struct s_empty;

// :face
// :fFloatRange
FloatRange float_range(float start, float end);
float float_range_len(FloatRange range);
// :fNum
float float_progress(float x, FloatRange range);
float float_map(float x, FloatRange x_range, FloatRange y_range);
float float_lerp(float start, float end, float progress);
float u_to_f(u i);
// :fRectangle
Rectangle rec_lerp(Rectangle start, Rectangle end, float progress);
Rectangle rec_from_circle(Vector2 center, float radius);
Vector2 rec_center(Rectangle rec);


#ifdef      MEMATH_IMPLEMENTATION
// memath implementation


// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :iFloatRange
FloatRange float_range(float start, float end) {
  return (FloatRange){.start=start, .end=end};
}
float float_range_len(FloatRange range) {
  return range.end - range.start;
}
// :iNum
float float_progress(float x, FloatRange range) {
  float len = x - range.start;
  float progress = len / float_range_len(range);

  return progress;
}
float float_map(float x, FloatRange x_range, FloatRange y_range) {
  return y_range.start + float_range_len(y_range) * float_progress(x, x_range);
}
// will not lerp outside start and end
float float_lerp(float start, float end, float progress) {
  return float_map(
    progress,
    (FloatRange){.start=0,.end=1},
    (FloatRange){.start=start,.end=end}
  );
}
float u_to_f(u i) {
  return (float)i;
}


// :iRectangle
Rectangle rec_lerp(Rectangle start, Rectangle end, float progress) {
  Rectangle lerped = {0};

  lerped.x = float_lerp(start.x, end.x, progress);
  lerped.y = float_lerp(start.y, end.y, progress);
  lerped.width = float_lerp(start.width, end.width  , progress);
  lerped.height= float_lerp(start.height, end.height, progress);

  return lerped;
}
Rectangle rec_from_circle(Vector2 center, float radius) {
  return (Rectangle){
    .x=center.x-radius,
    .y=center.y-radius,
    .width=2*radius,
    .height=2*radius,
  };
}
Vector2 rec_center(Rectangle rec) {
  return (Vector2){
    rec.x + rec.width/2,
    rec.y + rec.height/2,
  };
}


#endif   // MEMATH_IMPLEMENTATION
#endif   //_MEMATH_H_

