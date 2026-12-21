#ifdef    DEFINE_IMPLEMENTATION
#define PLAYER_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _PLAYER_H_
#define    _PLAYER_H_
// player interface
#include "noutil.h"
// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :fPlayer
void player_init();
void player_draw();
bool player_can_afford(u price);
void player_pay(u cost);
void player_increase_max_honey(u honey);
void player_add_honey(u honey);


#ifdef      PLAYER_IMPLEMENTATION
// player implementation
#include "rayinc.h"
#include "dr.h"
#include "relative.h"
#include "logger.h"



// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};
static u balance = 0;
static u max_balance = 0;

// :impl
// :iPlayer
void player_init() {
  balance = 1;
  max_balance= 1;
}
bool player_can_afford(u price) {
  return balance >= price;
}
void player_pay(u cost) {
  if (balance < cost) {
    balance = 0;
    return;
  }
  balance -= cost;
}
void player_draw() {


//  draw_text(text_format("%zu/%zu", balance, max_balance), 10,10,30, GREEN );
  //dr_honey(rel_rec(0.0,0.0,1.0,0.1), balance);

  dr_many_items_max(rel_rec(0.0,0.0,1.0,0.1), TEXTURE_HONEY_JAR, balance, max_balance);
}
void player_increase_max_honey(u honey) {
  max_balance += honey;
}
void player_add_honey(u honey) {
  balance += honey;
  if (balance > max_balance) {
    balance = max_balance;
  }
}

#endif   // PLAYER_IMPLEMENTATION
#endif   //_PLAYER_H_

