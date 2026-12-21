#ifdef    DEFINE_IMPLEMENTATION
#define GAME_STATE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _GAME_STATE_H_
#define    _GAME_STATE_H_
// game_state interface

#include "rayinc.h"
#include "noutil.h"

typedef struct sGameState {
  u screen_x_;
  u screen_y_;
  u frame;
} GameState;

// :fGameState
GameState gs_init();
void      gs_update(GameState* self);
void      gs_reset (GameState* self);
void      gs_draw  (GameState* self);
void      gs_free  (GameState* self);
void      gs_win   ();
void gs_game_init();

#ifdef      GAME_STATE_IMPLEMENTATION
// game_state implementation
#include "config.h"
#include "input.h"
#include "assets.h"
#include "music.h"
#include "cam.h"
#include "the_world.h"
#include "player.h"
#include "tutor.h"
#include "wave_spawn.h"
#include "relative.h"
#include "dr.h"



// :i
bool win_screen = false;
float restart_press= 0;

// :iGameState
GameState gs_init() {
  GameState self = {0};

  self.frame = 0;

  init_window(SCREEN_LEN_X, SCREEN_LEN_Y, GAME_NAME);
  init_audio_device();

  a_init();
  // :iinit
  gs_game_init();


  return self;
}
void gs_game_init() {
  win_screen = false;
  restart_press = 0;
  music_init();
  cam_init();
  the_world_init();
  input_init();
  player_init();
  tutorial_init();

  wave_init();
}
void      gs_win   () {
  win_screen = true;
}
void      gs_update(GameState* self) {
  self->frame++;
  music_update();
  if (win_screen) {
    if (is_mouse_button_down(MOUSE_BUTTON_LEFT)) {
      restart_press += time_one_frame()/3;
    } else {
      restart_press = 0;
    }
    if (restart_press >= 1.0f) {
      gs_game_init();
    }
  } else {
    input_update();

    cam_update();
    the_world_update();

    tutorial_update();
    wave_update();
  }
}
void gs_reset(GameState* self) {
  self->frame = 0;
}



void      gs_draw  (GameState* self) {
  (void)self;
  begin_drawing();
  clear_background(RAYWHITE);

  if (win_screen) {
    dr_texture_keep(rel_rec(0,0,1,1), TEXTURE_HAPPY);
    draw_circle_sector((Vector2){360,360}, 360, 0, 360*restart_press, 6, fade(GRAY,0.5));
  } else {

    cam_begin();
      the_world_draw();
    cam_end();



    //draw_text(text_format(" %zu ",self->frame ), 10, 10, 30, RED);



    input_draw();
    player_draw();
    tutorial_draw();
  }

    end_drawing();
}
void      gs_free  (GameState* self) {
  (void)self;
  close_audio_device();
  close_window();
}



#endif   // GAME_STATE_IMPLEMENTATION
#endif   //_GAME_STATE_H_

