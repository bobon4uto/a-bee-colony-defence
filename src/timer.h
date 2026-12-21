#ifdef    DEFINE_IMPLEMENTATION
#define TIMER_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _TIMER_H_
#define    _TIMER_H_
// timer interface

// :macro
// #define SOMETHING 1

// :types
typedef struct sTimer {
  float elapsed;
  float max;
} Timer;

typedef struct sPingPong{
  float pos;
  float dpos;
  float min;
  float max;
  bool up;
} PingPong;

// :glob
// extern Struct s_empty;

// :face
// :fTimer
float time_one_frame();
Timer timer_set(float max);
Timer timer_set_maxed(float max);
void timer_update(Timer* t);
bool timer_maxed(Timer t);
float timer_progress(Timer t);
void timer_reset(Timer* t);
bool timer_check(Timer* t);

// :fPingPong
PingPong ping_pong_d(float min, float max, float dpos);
PingPong ping_pong(float min, float max);
float unping_the_pong(PingPong pp);
void ping_pong_update(PingPong* pp);

#ifdef      TIMER_IMPLEMENTATION
// timer implementation
#include "memath.h"

// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :iTimer
float time_one_frame() {
  return 1.0f/60.0f;
}
void timer_update(Timer* t) {
  if(!timer_maxed(*t)) {
    t->elapsed += time_one_frame();
  }
}
Timer timer_set(float max) {
  return (Timer){ .elapsed = 0, .max = max };
}
Timer timer_set_maxed(float max) {
  return (Timer){ .elapsed = max, .max = max };
}
void timer_reset(Timer* t) {
  t->elapsed=0;
}
bool timer_check(Timer* t) {
  timer_update(t);
  bool maxed = timer_maxed(*t);
  if (maxed) {
    timer_reset(t);
  }
  return maxed;
}
bool timer_maxed(Timer t) {
  return t.elapsed >= t.max;
}
float timer_progress(Timer t) {
  return float_progress(t.elapsed, (FloatRange){.start=0, .end=t.max} );
}
// :iPingPong
PingPong ping_pong_d(float min, float max, float dpos) {
  return (PingPong){.pos=min,.min=min,.max=max,.dpos=dpos,.up=true};
}
PingPong ping_pong(float min, float max) {
  return ping_pong_d(min,max,time_one_frame() );
}
float unping_the_pong(PingPong pp) {
  return pp.pos;
}
void ping_pong_update(PingPong* pp) {
  if (pp->up) {
    pp->pos += pp->dpos;
    if (pp->pos > pp->max) {
      pp->up = false;
      pp->pos = pp->max;
    }
  } else {
    pp->pos -= pp->dpos;
    if (pp->pos < pp->min) {
      pp->up = true;
      pp->pos = pp->min;
    }
  }
}

#endif   // TIMER_IMPLEMENTATION
#endif   //_TIMER_H_

