#ifdef    DEFINE_IMPLEMENTATION
#define TUTOR_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _TUTOR_H_
#define    _TUTOR_H_
// tutor interface

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :fStruct
// Struct s_new();
void tutorial_init();
bool tutorial_is_running();
void tutorial_update();
void tutorial_draw();


#ifdef      TUTOR_IMPLEMENTATION
// tutor implementation
#include "timer.h"
#include "rayinc.h"
#include "memath.h"
#include "logger.h"
#include "input.h"
#include "cam.h"
#include "the_world.h"
#include "player.h"

// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;
typedef enum {
  TUTOR_BUILD_DORM,
  TUTOR_BUILD_BANK,
  TUTOR_BUILD_TOWER,
  TUTOR_DEFEND,
  TUTOR_END,
} TutorialStage;

// :iglob
// Struct s_empty = {0};
TutorialStage stage = TUTOR_BUILD_DORM;
static PingPong rotation = {0};
static PingPong pulse = {0};
static Timer first_enemy = {0};
static bool spawned_enemy= false;

// :iface

// :impl
// :iStruct
// Struct s_new() { return s_empty; }
void tutorial_init() {
  stage = TUTOR_BUILD_DORM;
  spawned_enemy= false;
  rotation = ping_pong_d(0,360, 1);
  pulse = ping_pong(1.0,1.2);
  first_enemy = timer_set(5);
  stage = TUTOR_BUILD_DORM;
}
bool tutorial_is_running() {
  return stage != TUTOR_END;
}
void tutorial_update() {
  ping_pong_update(&pulse);
  ping_pong_update(&rotation);


  switch (stage) {
    case TUTOR_BUILD_DORM: {
      if ( the_world_has_dorm() ) {
        stage = TUTOR_BUILD_BANK;
      }
    } break;
    case TUTOR_BUILD_BANK: {
      if ( the_world_has_two_banks() ) {
        stage = TUTOR_BUILD_TOWER;
      }
    } break;
    case TUTOR_BUILD_TOWER: {
      if ( the_world_has_tower() ) {
        stage = TUTOR_DEFEND;
      }
    } break;
    case TUTOR_DEFEND: {
      if (spawned_enemy) {
        if ( !the_world_enemies_are_on_the_field() ) {
          stage = TUTOR_END;
        }
      } else {
        if (timer_check(&first_enemy)) {
          enemy_spawn(ENEMY_MITE);

          spawned_enemy = true;
        }
      }
    } break;
    case TUTOR_END: {
    } break;
  }
}
void tutorial_draw_on_stage() {
}
void tutor_point_at_v(Vector2 v, float radius) {
  draw_ring(v,
      unping_the_pong(pulse)*radius*0.8, unping_the_pong(pulse)*radius, 0+unping_the_pong(rotation), 360+unping_the_pong(rotation), 6, RED);
}
void tutor_point_at_rec(Rectangle rec) {
  //Rectangle point_rec = rec_dig_in(rec, -pulse);
  rec_center(rec);

 // draw_rectangle_rec(rec, BLUE);
  //draw_circle_v(rec_center(rec), unping_the_pong(pulse)*100, RED);
  tutor_point_at_v(rec_center(rec), rec.width/2);
 // draw_ring(rec_center(rec),
  //    unping_the_pong(pulse)*rec.width/2, unping_the_pong(pulse)*140, 0+unping_the_pong(rotation), 360+unping_the_pong(rotation), 6, RED);

}
void tutorial_draw_tutor_dorm() {
  Input input = input_get();

  if (input.state == IS_NORMAL) {
    tutor_point_at_rec(input.build.visible_rec);
  } else if (input.state == IS_CHOOSE_BUILD) {
    tutor_point_at_rec(input.build_choose[BUILDING_DORM].visible_rec);
  } else if (input.state == IS_DO_BUILD) {
    if (input.trying_to_build == BUILDING_DORM) {
      cam_begin();
        tutor_point_at_v(hex_get_pos(52), 60);
      cam_end();
    } else {
      tutor_point_at_rec(input.build_cancel.visible_rec);
    }
  }
}
void tutorial_draw_tutor_bank() {
  Input input = input_get();

  if (player_can_afford(input.build_choose[BUILDING_BANK].cost)) {
    if (input.state == IS_NORMAL) {
      tutor_point_at_rec(input.build.visible_rec);
    } else if (input.state == IS_CHOOSE_BUILD) {
      tutor_point_at_rec(input.build_choose[BUILDING_BANK].visible_rec);
    } else if (input.state == IS_DO_BUILD) {
      if (input.trying_to_build == BUILDING_BANK) {
        cam_begin();
          tutor_point_at_v(hex_get_pos(46), 60);
        cam_end();
      } else {
        tutor_point_at_rec(input.build_cancel.visible_rec);
      }
    }
  }
}
void tutorial_draw_tutor_tower() {
  Input input = input_get();

  if (player_can_afford(input.build_choose[BUILDING_TOWER].cost)) {
    if (input.state == IS_NORMAL) {
      tutor_point_at_rec(input.build.visible_rec);
    } else if (input.state == IS_CHOOSE_BUILD) {
      tutor_point_at_rec(input.build_choose[BUILDING_TOWER].visible_rec);
    } else if (input.state == IS_DO_BUILD) {
      if (input.trying_to_build == BUILDING_TOWER) {
        cam_begin();
          tutor_point_at_v(hex_get_pos(26), 60);
        cam_end();
      } else {
        tutor_point_at_rec(input.build_cancel.visible_rec);
      }
    }
  }
}
void tutorial_draw_tutor_defend() {
  Input input = input_get();
  if (the_world_enemies_are_on_the_field()) {
    if (input.state == IS_NORMAL) {
      tutor_point_at_rec(input.attack.visible_rec);
    } else if (input.state == IS_DO_ATTACK) {
      cam_begin();
        tutor_point_at_v(enemy_get_pos(), 60);
      cam_end();
    }
  }
}
void tutorial_draw() {
  switch (stage) {
    case TUTOR_BUILD_DORM: tutorial_draw_tutor_dorm(); break;
    case TUTOR_BUILD_BANK: tutorial_draw_tutor_bank(); break;
    case TUTOR_BUILD_TOWER: tutorial_draw_tutor_tower(); break;
    case TUTOR_DEFEND: tutorial_draw_tutor_defend(); break;
    default: break;
  }

}

#endif   // TUTOR_IMPLEMENTATION
#endif   //_TUTOR_H_

