#ifdef    DEFINE_IMPLEMENTATION
#define WAVE_SPAWN_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _WAVE_SPAWN_H_
#define    _WAVE_SPAWN_H_
// wave_spawn interface

#include "noutil.h"
// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :fStruct
// Struct s_new();
void wave_update();
void wave_init();
bool the_end_of_waves();


#ifdef      WAVE_SPAWN_IMPLEMENTATION
// wave_spawn implementation

#include "assets.h"
#include "music.h"
#include "tutor.h"
#include "timer.h"
#include "the_world.h"
// :imacro
// #define SOMETHING2 2
Timer wave_timer = {0};
u wave_num = 0;
// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :iStruct
// Struct s_new() { return s_empty; }
void wave_init() {
  wave_timer = timer_set(10.0f);
  wave_num = 0;
}
bool the_end_of_waves() {
  //return wave_num > 1 ;
  return wave_num > 22 ;
}
void spawn_mites(u num) {
  for (u i = 0; i<num; i++) {
    spawn_mite();
  }
}
void spawn_wasps(u num) {
  for (u i = 0; i<num; i++) {
    spawn_wasp();
  }
}
void spawn_red_wasps(u num) {
  for (u i = 0; i<num; i++) {
    spawn_red_wasp();
  }
}
void spawn_birds(u num) {
  for (u i = 0; i<num; i++) {
    spawn_bird();
  }
}

void spawn_wave() {
  switch (wave_num) {
case 0: {
  spawn_mites(5);
} break;
case 1: {
  spawn_mites(5);
} break;
case 2: {
  spawn_mites(5);
} break;
case 3: {
  spawn_wasps(1);
} break;
case 4: {
} break;
case 5: {
  spawn_mites(5);
} break;
case 6: {
  spawn_mites(10);
} break;
case 7: {
  spawn_mites(5);
} break;
case 8: {
  spawn_mites(5);
  spawn_wasps(1);
} break;
case 9: {
  spawn_mites(5);
} break;
case 10: {
  spawn_mites(5);
  spawn_wasps(1);
} break;
case 11: {
  spawn_red_wasp();
  music_switch(MUSIC_BATTLE_NORMAL);
} break;
case 12: {
  spawn_red_wasps(1);
  spawn_mites(5);
} break;
case 13: {
  spawn_mites(30);
} break;
case 14: {
  spawn_red_wasps(3);
  spawn_wasps(2);
} break;
case 15: {
  spawn_birds(1);
} break;
case 16: {
  spawn_red_wasps(3);
  spawn_wasps(2);
} break;
case 17: {
  spawn_birds(1);
  spawn_red_wasps(3);
  spawn_wasps(2);
} break;
case 18: {
  spawn_birds(3);
} break;
case 19: {
  spawn_red_wasps(2);
  spawn_mites(30);
  spawn_wasps(2);
} break;
case 20: {
  spawn_mites(5);
} break;
case 21: {
} break;
case 22: {
  spawn_bear_paw(true);
  spawn_bear_paw(false);
  music_switch(MUSIC_BATTLE_DEADLY);
} break;
default: {
} break;
  }
  wave_num += 1;
}
void wave_update() {
  if (!tutorial_is_running()){
    if (timer_check(&wave_timer)) {
      spawn_wave();
    }
  }
}


#endif   // WAVE_SPAWN_IMPLEMENTATION
#endif   //_WAVE_SPAWN_H_

