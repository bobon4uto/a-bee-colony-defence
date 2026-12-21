#ifdef    DEFINE_IMPLEMENTATION
#define INPUT_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _INPUT_H_
#define    _INPUT_H_
// input interface
#include "rayinc.h"
#include "building.h"
#include "assets.h"
#include "timer.h"

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

typedef struct sButtonState {
  bool up,down,pressed,released;

} ButtonState;

typedef enum {
  IS_NORMAL,
  IS_CHOOSE_BUILD,
  IS_DO_BUILD,
  IS_DO_ATTACK,
  IS_DO_RETRY,
  IS_DO_HAPPY,
} InputState;
typedef enum {
  IA_NONE,
  IA_BUILD,
  IA_ATTACK,
} InputAction;


typedef struct sVisualButton {
  Rectangle rec;
  Rectangle off_rec;
  Rectangle visible_rec;
  Timer animation;
  InputState target_state;
  TextureID texture;
  TextureID frame;
  u cost;
} VisualButton;
typedef struct sInput {
  InputState state;
  InputAction action;
  BuildingKind trying_to_build;
  VisualButton happy;
  VisualButton happy_retry;
  VisualButton build;
  VisualButton build_choose[BUILDING_COUNT];
  // BUILDING_DORM,
  // BUILDING_TOWER,
  // BUILDING_BANK,
  // BUILDING_BUNKER,
  VisualButton attack;
  VisualButton attack_cancel;
  VisualButton build_cancel;
  VisualButton retry;
  Rectangle build_rec;
  Rectangle attack_rec;
  Vector2 pointer;
  float zoom;
  bool inside_attack, inside_build;
} Input;

// :glob
// extern Struct s_empty;

// :face
// :fVisualButton
void vb_update(VisualButton* vb);
bool vb_hit(VisualButton vb, Vector2 mouse_pos);
void vb_draw(VisualButton vb);
// :fInput
// Struct s_new();
Input input_get();
void input_update();
void input_draw();
void input_debug();
void input_init();
void input_switch_state(InputState state);


#ifdef      INPUT_IMPLEMENTATION
// input implementation
#include "dr.h"
#include "relative.h"
#include "cam.h"
#include "noutil.h"
#include "memath.h"
#include "player.h"
#include "game_state.h"
// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};
Input input = {0};
float retry_hold = 0;

// :impl
// :iButtonState
ButtonState button_state_off() {
  ButtonState bs = {0};
  bs.up        = true ;
  bs.down      = false;
  bs.pressed   = false;
  bs.released  = false;
  return bs;
}
ButtonState button_state_of_mouse() {
  ButtonState bs = {0};
  bs.up        = is_mouse_button_up      (MOUSE_BUTTON_LEFT);
  bs.down      = is_mouse_button_down    (MOUSE_BUTTON_LEFT);
  bs.pressed   = is_mouse_button_pressed (MOUSE_BUTTON_LEFT);
  bs.released  = is_mouse_button_released(MOUSE_BUTTON_LEFT);
  return bs;
}
// :iVisualButton
void vb_update(VisualButton* vb) {
  timer_update(&vb->animation);
  Rectangle anim_start = {0};
  Rectangle anim_end = {0};
  if (vb->target_state == input.state) {
    anim_start = vb->off_rec;
    anim_end   = vb->rec;
  } else {
    anim_start = vb->rec;
    anim_end   = vb->off_rec;
  }
  if (timer_maxed(vb->animation)) {
    vb->visible_rec = vb->rec;
  } else {
    vb->visible_rec = rec_lerp(anim_start, anim_end, timer_progress(vb->animation));
  }

}
bool vb_hit(VisualButton vb, Vector2 mouse_pos) {
  return check_collision_point_rec(mouse_pos, vb.rec) && vb.target_state == input.state && is_mouse_button_pressed(MOUSE_BUTTON_LEFT);
}
void vb_draw(VisualButton vb) {
  if (!timer_maxed(vb.animation) || vb.target_state == input.state) {

    bool dim = true;
    if (player_can_afford(vb.cost)) {
      dim = false;
    }

    dr_texture_in_frame_opt_dim(vb.visible_rec, vb.texture, vb.frame, dim);
    dr_honey(vb.visible_rec, vb.cost);
  }
}
void vb_reset(VisualButton* vb) {
  if (vb->target_state == input.state) {
    timer_reset(&vb->animation);
  }
}
// :iInput
Input input_get() {
  return input;
}
void input_reset_buttons_timers() {


  vb_reset(&input.build);
  vb_reset(&input.attack);
  vb_reset(&input.attack_cancel);
  vb_reset(&input.build_cancel);
  vb_reset(&input.retry);
  vb_reset(&input.happy_retry);
  vb_reset(&input.happy);
  for (BuildingKind i=0; i<BUILDING_COUNT; i++) {
    vb_reset(&input.build_choose[i]);
  }
}
void input_switch_state(InputState state) {
  if (input.state != state) {
    input_reset_buttons_timers();
    input.state = state;
    input_reset_buttons_timers();
  }
}
void input_update() {
  Vector2 mouse_pos = get_mouse_position();
  if (is_key_pressed(KEY_ONE)) {
    if (input.state != IS_DO_ATTACK) {
      input_switch_state(IS_DO_ATTACK);
    } else {
      input_switch_state(IS_NORMAL);
    }
  } else if (is_key_pressed(KEY_TWO)) {
    if (player_can_afford(building_get_cost(BUILDING_BANK))) {
      input.trying_to_build = BUILDING_BANK;
      input_switch_state(IS_DO_BUILD);
    }
  } else if (is_key_pressed(KEY_THREE)) {
    if (player_can_afford(building_get_cost(BUILDING_TOWER))) {
      input.trying_to_build = BUILDING_TOWER;
      input_switch_state(IS_DO_BUILD);
    }
  } else if (is_key_pressed(KEY_FOUR)) {
    if (player_can_afford(building_get_cost(BUILDING_DORM))) {
      input.trying_to_build = BUILDING_DORM;
      input_switch_state(IS_DO_BUILD);
    }
  }
  input.action = IA_NONE;
  input.zoom = 0;
  //input.zoom = get_mouse_wheel_move();
  input.inside_attack= false;
  input.inside_build= false;



  if ( vb_hit(input.build, mouse_pos) ) {
    input_switch_state(IS_CHOOSE_BUILD);
    return;
  }
  if ( vb_hit(input.attack_cancel, mouse_pos) ) {
    input_switch_state(IS_NORMAL);
    return;
  }
  if ( vb_hit(input.build_cancel, mouse_pos) ) {
    input_switch_state(IS_NORMAL);
    return;
  }
  // if ( vb_hit(input.retry, mouse_pos) ) {
  //   gs_game_init();
  //   return;
  // }
  if (check_collision_point_rec(mouse_pos, input.happy_retry.rec) && input.happy_retry.target_state == input.state && is_mouse_button_down(MOUSE_BUTTON_LEFT)) {
    retry_hold += time_one_frame();
    if (retry_hold > 1.0f) {
      gs_game_init();
    }
    return;
  } else {
    retry_hold = 0;
  }
  // if ( vb_hit(input.happy_retry, mouse_pos) ) {
  //   gs_game_init();
  //   return;
  // }


  if ( vb_hit(input.attack, mouse_pos) ) {
    input_switch_state(IS_DO_ATTACK);
    return;
  }
  for (BuildingKind i=0; i<BUILDING_COUNT; i++) {
    if ( vb_hit(input.build_choose[i], mouse_pos) ) {
      if (player_can_afford(input.build_choose[i].cost)) {
        if (i == BUILDING_CANCEL) {
          input_switch_state(IS_NORMAL);
        } else {
          input.trying_to_build = i;
          input_switch_state(IS_DO_BUILD);
        }
      }
      return;
    }
  }


  input.pointer = cam_mouse_to_the_world(mouse_pos);

  if (input.state == IS_DO_BUILD) {
    if ( is_mouse_button_pressed(MOUSE_BUTTON_LEFT) ) {
      input.action = IA_BUILD;
    }
  } else if (input.state == IS_DO_RETRY) {
  } else if (input.state == IS_DO_HAPPY) {
  } else if (input.state == IS_DO_ATTACK) {
    if ( is_mouse_button_pressed(MOUSE_BUTTON_LEFT) ) {
      input.action = IA_ATTACK;
    }
  } else if (input.state == IS_NORMAL) {
  } else {
    if ( is_mouse_button_pressed(MOUSE_BUTTON_LEFT) ) {
      // pressed on any space thats not a button while button menus are out.
      input_switch_state(IS_NORMAL);
    }
  }
  return;


}
void input_draw() {

  //updates here to prevent flashing
  vb_update(&input.build);
  vb_draw(input.build);
  vb_update(&input.attack);
  vb_draw(input.attack);
  vb_update(&input.attack_cancel);
  vb_draw(input.attack_cancel);
  vb_update(&input.build_cancel);
  vb_draw(input.build_cancel);
  vb_update(&input.retry);
  vb_draw(input.retry);
  vb_update(&input.happy_retry);
  vb_draw(input.happy_retry);
  vb_update(&input.happy);
  vb_draw(input.happy);

  draw_circle_sector((Vector2){360,360}, 360, 0, 360*retry_hold, 6, fade(GRAY,0.5));

  for (u i=0;i<BUILDING_COUNT;i++) {
    vb_update(&input.build_choose[i]);
    vb_draw(input.build_choose[i]);
  }
  input_debug();
}
const char* yesno(bool b) {
  return b?"yes":"no";
}
void input_debug() {
}
void input_init() {

  retry_hold = 0;


  // TEXTURE_DO_BUILD
  // TEXTURE_DO_ATTACK
  // TEXTURE_DO_BUILD_FRAME
  // TEXTURE_DO_ATTACK_FRAME
  // TEXTURE_CHOOSE_FRAME

  const float anim_time= 0.5;
  input = (Input){0};

  input.attack = (VisualButton){0};
  input.attack.rec = rel_rec(0.0,0.7,0.3,1.0);
  input.attack.off_rec = input.attack.rec;
  input.attack.off_rec.x -= input.attack.off_rec.width;
  input.attack.off_rec.y += input.attack.off_rec.height;
  input.attack.target_state = IS_NORMAL;
  input.attack.texture = TEXTURE_DO_ATTACK;
  input.attack.frame   = TEXTURE_DO_ATTACK_FRAME;
  input.attack.animation = timer_set_maxed(anim_time);
  input.attack.cost = 0;

  input.attack_cancel = (VisualButton){0};
  input.attack_cancel.rec = rel_rec(0.0,0.8,0.2,1.0);
  input.attack_cancel.off_rec = input.attack_cancel.rec;
  input.attack_cancel.off_rec.x -= input.attack_cancel.off_rec.width;
  input.attack_cancel.off_rec.y += input.attack_cancel.off_rec.height;
  input.attack_cancel.target_state = IS_DO_ATTACK;
  input.attack_cancel.texture = TEXTURE_DO_ATTACK_CANCEL;
  input.attack_cancel.frame   = TEXTURE_DO_ATTACK_FRAME;
  input.attack_cancel.animation = timer_set_maxed(anim_time);
  input.attack_cancel.cost = 0;

  input.build_cancel = (VisualButton){0};
  input.build_cancel.rec = rel_rec(0.8,0.8,1.0,1.0);
  input.build_cancel.off_rec = input.build_cancel.rec;
  input.build_cancel.off_rec.x += input.build_cancel.off_rec.width;
  input.build_cancel.off_rec.y += input.build_cancel.off_rec.height;
  input.build_cancel.target_state = IS_DO_BUILD;
  input.build_cancel.texture = TEXTURE_BUILDING_CANCEL;
  input.build_cancel.frame   = TEXTURE_DO_BUILD_FRAME;
  input.build_cancel.animation = timer_set_maxed(anim_time);
  input.build_cancel.cost = 0;


  input.retry = (VisualButton){0};
  input.retry.rec = rel_rec(0.2,0.2,0.8,0.8);
  input.retry.off_rec = input.retry.rec;
  input.retry.off_rec = rel_rec(0.4,0.4,0.6,0.6);
  input.retry.target_state = IS_DO_RETRY;
  input.retry.texture = TEXTURE_SAD;
  input.retry.frame   = TEXTURE_GENERAL_FRAME;
  input.retry.animation = timer_set_maxed(anim_time);
  input.retry.cost = 0;


  input.happy_retry = (VisualButton){0};
  input.happy_retry.rec = rel_rec(0.2,0.8,0.8,1.0);
  input.happy_retry.off_rec = rel_rec(0.4,0.4,0.6,0.6);
  input.happy_retry.target_state = IS_DO_RETRY;
  input.happy_retry.texture = TEXTURE_RETRY;
  input.happy_retry.frame   = TEXTURE_GENERAL_FRAME;
  input.happy_retry.animation = timer_set_maxed(anim_time);
  input.happy_retry.cost = 0;


  input.happy = (VisualButton){0};
  input.happy.rec = rel_rec(0.2,0.2,0.8,0.8);
  input.happy.off_rec = rel_rec(0.4,0.4,0.6,0.6);
  input.happy.target_state = IS_DO_HAPPY;
  input.happy.texture = TEXTURE_HAPPY;
  input.happy.frame   = TEXTURE_GENERAL_FRAME;
  input.happy.animation = timer_set_maxed(anim_time);
  input.happy.cost = 0;



  input.build = (VisualButton){0};
  input.build .rec = rel_rec(0.7,0.7,1.0,1.0);
  input.build.off_rec = input.build.rec;
  input.build.off_rec.x += input.build.off_rec.width;
  input.build.off_rec.y += input.build.off_rec.height;
  input.build .target_state = IS_NORMAL;
  input.build.texture = TEXTURE_DO_BUILD;
  input.build.frame   = TEXTURE_DO_BUILD_FRAME;
  input.build.animation = timer_set_maxed(anim_time);
  input.build.cost = 0;


  for (u i=0; i<BUILDING_COUNT; i++) {
    const float box_size = 0.25;
    const float first_box_start_x = 1.0-box_size;
    const float first_box_start_y = 1.0-box_size;
    const float first_box_end_x = 1.0;
    const float first_box_end_y = 1.0;
    input.build_choose[i].rec = rel_rec(
        first_box_start_x - box_size*i,
        first_box_start_y,
        first_box_end_x - box_size*i,
        first_box_end_y
      );
    input.build_choose[i].target_state = IS_CHOOSE_BUILD;
    input.build_choose[i].texture = TEXTURE_BUILDING_DORM + i;
    input.build_choose[i].frame   = TEXTURE_CHOOSE_FRAME;
    input.build_choose[i].animation = timer_set_maxed(anim_time);

    input.build_choose[i].cost = building_get_cost(i);
    input.build_choose[i].off_rec = rel_rec(
        first_box_end_x,
        first_box_start_y,
        first_box_end_x + box_size,
        first_box_end_y
      );
  }

}

#endif   // INPUT_IMPLEMENTATION
#endif   //_INPUT_H_

