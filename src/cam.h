#ifdef    DEFINE_IMPLEMENTATION
#define CAM_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _CAM_H_
#define    _CAM_H_
// cam interface
#include "rayinc.h"

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :fStruct
// Struct s_new();
void cam_init();
void cam_begin();
void cam_end();
void cam_update();
Vector2 cam_mouse_to_the_world(Vector2 mouse_pos);


#ifdef      CAM_IMPLEMENTATION
// cam implementation
#include "config.h"
#include "rayinc.h"
#include "input.h"

// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};
Camera2D cam = {0};

// :impl
// :iStruct
// Struct s_new() { return s_empty; }
void cam_init() {
  cam = (Camera2D) {
    .offset = (Vector2){SCREEN_LEN_X/2, SCREEN_LEN_Y/2},
    .target = (Vector2) {0,0},
    .rotation = 0,
    .zoom = 1,
  };
}
void cam_begin() {
  begin_mode2_d(cam);
}
void cam_end() {
  end_mode2_d();
}
void cam_update() {
  Input input = input_get();
  (void)input;
#define MAX_ZOOM 5
#define MIN_ZOOM 1
  cam.zoom += input.zoom/10;
  if (cam.zoom < MIN_ZOOM) {
    cam.zoom = MIN_ZOOM;
  }
  if (cam.zoom > MAX_ZOOM) {
    cam.zoom = MAX_ZOOM;
  }
}
Vector2 cam_mouse_to_the_world(Vector2 mouse_pos) {
  const Vector2 r0 = mouse_pos;
  const Vector2 r1 = vector2_subtract(r0, cam.offset);
  const Vector2 r2 = vector2_scale   (r1, 1/cam.zoom);
  const Vector2 r3 = vector2_add     (r2, cam.target);
  return r3;
}

#endif   // CAM_IMPLEMENTATION
#endif   //_CAM_H_

