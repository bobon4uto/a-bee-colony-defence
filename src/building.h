#ifdef    DEFINE_IMPLEMENTATION
#define BUILDING_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _BUILDING_H_
#define    _BUILDING_H_
// building interface
#include "noutil.h"
#include "assets.h"
#include "timer.h"
// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;
typedef enum {
  BUILDING_DORM,
  BUILDING_TOWER,
  BUILDING_BANK,
  BUILDING_CANCEL,
  BUILDING_COUNT,
} BuildingKind;
typedef struct sBuilding {
  BuildingKind kind;
  float build_progress;
  Timer honey_timer;
  Timer bee_spawn;
  float hp;
} Building;
// :glob
// extern Struct s_empty;

// :face
// :fStruct
// Struct s_new();
u building_get_cost(BuildingKind kind);
Building building_start_build(BuildingKind kind);
TextureID building_get_texture_id(Building b);


#ifdef      BUILDING_IMPLEMENTATION
// building implementation


// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :iBuilding
Building building_start_build(BuildingKind kind) {
  Building b = {0};
  b.hp = 100;
  b.kind = kind;
  b.build_progress = 0;
  b.honey_timer = timer_set(5);
  b.bee_spawn = timer_set(10);
  if (b.kind == BUILDING_CANCEL) {
    b.build_progress = 1;
  }
  return b;
}
u building_get_cost(BuildingKind kind) {
  switch (kind) {
    case BUILDING_DORM:  return 2;
    case BUILDING_TOWER: return 3;
    case BUILDING_BANK:  return 1;
    case BUILDING_CANCEL:  return 0;
    default: return 0;
  }
}
TextureID building_get_texture_id(Building b) {
  switch (b.kind) {
    case BUILDING_DORM:  return TEXTURE_BUILDING_DORM;
    case BUILDING_TOWER: return TEXTURE_BUILDING_TOWER;
    case BUILDING_BANK:  return TEXTURE_BUILDING_BANK;
    default: return TEXTURE_EMPTY;
  }
}

#endif   // BUILDING_IMPLEMENTATION
#endif   //_BUILDING_H_

