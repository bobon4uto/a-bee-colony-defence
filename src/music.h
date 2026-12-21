#ifdef    DEFINE_IMPLEMENTATION
#define MUSIC_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _MUSIC_H_
#define    _MUSIC_H_
// music interface

#include "assets.h"
// :macro
// #define SOMETHING 1

// :types

// :glob

// :face
// :fMusic
void music_init();
void music_stop();
void music_play();
void music_switch(MusicID id);
void music_update();



#ifdef      MUSIC_IMPLEMENTATION
// music implementation

#include "assets.h"

// :imacro

// :itypes

// :iglob
MusicID playing_now = MUSIC_CHILL;

// :impl
// :iMusic
void music_init() {
  music_switch(MUSIC_CHILL);
  music_play();
}
void music_stop() {
  stop_music_stream( a_music(playing_now) );
}
void music_play() {
  play_music_stream( a_music(playing_now) );
}
void music_switch(MusicID id) {
  if (playing_now != id) {
    music_stop();
    playing_now = id;
    music_play();
  }
}
void music_update() {
  update_music_stream( a_music(playing_now) );
}

#endif   // MUSIC_IMPLEMENTATION
#endif   //_MUSIC_H_

