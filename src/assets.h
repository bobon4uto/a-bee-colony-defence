#ifdef    DEFINE_IMPLEMENTATION
#define ASSETS_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _ASSETS_H_
#define    _ASSETS_H_
// assets interface
#include "rayinc.h"

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

#define TEXTURE_LIST(T) \
  T(TEXTURE_BEE_BASIC,                "./assets/sprites/bees/bee_basic.png") \
  T(TEXTURE_BEE_WORKER_DEBUG,         "./assets/sprites/bees/bee_worker_debug.png") \
  T(TEXTURE_BEE_DRONE_DEBUG,          "./assets/sprites/bees/bee_drone_debug.png") \
  T(TEXTURE_BEE_DRONE_AURA,          "./assets/sprites/bees/drone_aura.png") \
  T(TEXTURE_BEE_DRONE_EDGY,          "./assets/sprites/bees/drone_edgy.png") \
  T(TEXTURE_BEE_DRONE_SWAGGY,          "./assets/sprites/bees/drone_swaggy.png") \
  T(TEXTURE_BEE_WORKER_AURA,          "./assets/sprites/bees/worker_aura.png") \
  T(TEXTURE_BEE_WORKER_EDGY,          "./assets/sprites/bees/worker_edgy.png") \
  T(TEXTURE_BEE_WORKER_SWAGGY,          "./assets/sprites/bees/worker_swaggy.png") \
  \
  T(TEXTURE_HAPPY,                    "./assets/sprites/ui/happy.png") \
  T(TEXTURE_SAD,                      "./assets/sprites/ui/sad.png") \
  T(TEXTURE_RETRY,                    "./assets/sprites/ui/retry.png") \
  T(TEXTURE_DO_BUILD,                 "./assets/sprites/ui/do_build.png") \
  T(TEXTURE_DO_ATTACK,                "./assets/sprites/ui/do_attack.png") \
  T(TEXTURE_DO_ATTACK_CANCEL,         "./assets/sprites/ui/attack_cancel.png") \
  T(TEXTURE_GENERAL_FRAME,            "./assets/sprites/ui/general_frame.png") \
  T(TEXTURE_DO_BUILD_FRAME,           "./assets/sprites/ui/do_build_frame.png") \
  T(TEXTURE_DO_ATTACK_FRAME,          "./assets/sprites/ui/do_attack_frame.png") \
  T(TEXTURE_CHOOSE_FRAME,             "./assets/sprites/ui/choice_frame.png") \
  T(TEXTURE_HONEY_JAR,                "./assets/sprites/ui/honey_jar.png") \
  \
  T(TEXTURE_BUILDING_DORM,            "./assets/sprites/buildings/building_dorm.png") \
  T(TEXTURE_BUILDING_TOWER,           "./assets/sprites/buildings/building_tower.png") \
  T(TEXTURE_BUILDING_BANK,            "./assets/sprites/buildings/building_bank.png") \
  T(TEXTURE_BUILDING_CANCEL,          "./assets/sprites/buildings/building_cancel.png") \
  \
  T(TEXTURE_ENEMY_MITE,               "./assets/sprites/enemies/mite.png") \
  T(TEXTURE_ENEMY_BEAR_PAW,           "./assets/sprites/enemies/bear_paw.png") \
  T(TEXTURE_ENEMY_BIRD_BEE_EATER,     "./assets/sprites/enemies/bird_bee_eater.png") \
  T(TEXTURE_ENEMY_RED_WASP,           "./assets/sprites/enemies/red_wasp.png") \
  T(TEXTURE_ENEMY_WASP,               "./assets/sprites/enemies/wasp.png") \
  \
  T(TEXTURE_EMPTY,                  "./assets/sprites/empty.png")

#define BUILD_ENUM(LIST_ITEM, _) LIST_ITEM,
typedef enum {
TEXTURE_LIST(BUILD_ENUM)
  TEXTURE_COUNT,
} TextureID;

#define MUSIC_LIST(T) \
  T(MUSIC_CHILL,         "./assets/music/chill/chill-evening-with-bees-singing.wav") \
  T(MUSIC_BATTLE_NORMAL, "./assets/music/battle-normal/kirill_r_16bit_bee.mp3") \
  T(MUSIC_BATTLE_DEADLY, "./assets/music/battle-deadly/bumblebee_loop.ogg") \

typedef enum {
MUSIC_LIST(BUILD_ENUM)
  MUSIC_COUNT,
} MusicID;

// :glob
// extern Struct s_empty;

// :face
// :fAssets
void a_init();
Texture a_texture(TextureID id);
Music a_music(MusicID id);


#ifdef      ASSETS_IMPLEMENTATION
// assets implementation


// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;
typedef struct sAssets {
  Texture textures[TEXTURE_COUNT];
  Music musics[MUSIC_COUNT];
} Assets;

// :iglob
Assets assets = {0};

// :impl
// :iAssets
void a_init() {
#define TEXTURE_BUILD_INIT(LIST_ITEM, SRC) case LIST_ITEM: assets.textures[LIST_ITEM] = load_texture(SRC); break;
  for (int i = 0; i<TEXTURE_COUNT; ++i) {
    switch (i) {
      TEXTURE_LIST(TEXTURE_BUILD_INIT)
      default: break;
    }
  }
#define MUSIC_BUILD_INIT(LIST_ITEM, SRC) case LIST_ITEM: assets.musics[LIST_ITEM] = load_music_stream(SRC); break;
  for (int i = 0; i<MUSIC_COUNT; ++i) {
    switch (i) {
      MUSIC_LIST(MUSIC_BUILD_INIT)
      default: break;
    }
  }
}
Texture a_texture(TextureID id) {
  if (id < 0 || id >= TEXTURE_COUNT) {
    return (Texture){0};
  }
  return assets.textures[id];
}
Music a_music(MusicID id) {
  return assets.musics[id];
}



#endif   // ASSETS_IMPLEMENTATION
#endif   //_ASSETS_H_

