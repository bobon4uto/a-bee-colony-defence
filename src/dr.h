#ifdef    DEFINE_IMPLEMENTATION
#define DR_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _DR_H_
#define    _DR_H_
// dr interface
#include "rayinc.h"
#include "assets.h"
#include "noutil.h"
// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :fdr
// Struct s_new();
void dr_button_fixed(Rectangle rec, TextureID id);
void dr_texture_strech(Rectangle rec, TextureID id);
void dr_button_img(float left, float top, float right, float bottom, TextureID img_id);
void dr_texture_rotated(TextureID id, Vector2 position, float rotation);
void dr_texture_rotated_fade_in(TextureID id, Vector2 position, float rotation, float progress);
void dr_texture_in_frame(Rectangle rec, TextureID id, TextureID frame_id);
void dr_texture_keep(Rectangle rec, TextureID id);
void dr_texture_keep_opt_dim(Rectangle rec, TextureID id, bool dim);
void dr_honey(Rectangle frame_rec, u amount);
void dr_texture_strech_opt_dim(Rectangle rec, TextureID id, bool dim);
void dr_texture_in_frame_opt_dim(Rectangle rec, TextureID id, TextureID frame_id, bool dim);
void dr_many_textures(Rectangle frame_rec, TextureID texture_id, u amount);
void dr_many_items_max(Rectangle frame_rec, TextureID texture_id, u amount, u max);

#ifdef      DR_IMPLEMENTATION
// dr implementation
#include "memath.h"
#include "relative.h"
#include "logger.h"

// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :idr
void dr_many_items_max(Rectangle frame_rec, TextureID texture_id, u amount, u max) {
  u part_num = 1 + max/25;
  for (u j = 0; j<part_num; j++ ) {
    u local_max = 25;
    u local_amount = 25;
    if ((j+1)*25 > max) {
      local_max = max - j*25;
      if ((j)*25 > max) {
        local_max = 0;
      }
    }
    if ((j+1)*25 > amount) {
      local_amount = amount - j*25;
      if ((j)*25 > amount) {
        local_amount = 0;
      }
    }
    Rectangle rec_vert_split = rec_split_y_get_i(frame_rec, part_num, j);
    rec_vert_split.x -= j%20;
    for (u i=0;i<25;++i) {
      Rectangle rec = rec_split_x_get_i(rec_vert_split, 25, i);
      if (i < local_max) {
        dr_texture_keep_opt_dim(rec, texture_id, true);
        if (i < local_amount) {
          dr_texture_keep(rec, texture_id);
        }
      }
    }

  }

}
void dr_many_textures(Rectangle frame_rec, TextureID texture_id, u amount) {
  Texture honey = a_texture(texture_id);
  Rectangle bottom_line = rec_dig_in_x(rec_set_height_keep_bottom_position(frame_rec, honey.height), 0.2);

  for (u i=0;i<amount;++i) {
    Rectangle rec = rec_split_x_get_i(bottom_line, amount, i);
    dr_texture_keep(rec, texture_id);
  }
}
void dr_honey(Rectangle frame_rec, u amount) {
  dr_many_textures(frame_rec, TEXTURE_HONEY_JAR, amount);

}
/// strech the image
void dr_texture_in_frame_opt_dim(Rectangle rec, TextureID id, TextureID frame_id, bool dim) {
  dr_texture_strech_opt_dim(rec, frame_id, dim);
  Rectangle texture_rec = rec_dig_in(rec, 0.1);
  dr_texture_strech_opt_dim(texture_rec, id, dim);
}
void dr_texture_in_frame(Rectangle rec, TextureID id, TextureID frame_id) {
  dr_texture_strech(rec, frame_id);
  Rectangle texture_rec = rec_dig_in(rec, 0.1);
  dr_texture_strech(texture_rec, id);
}
void dr_texture_strech_opt_dim(Rectangle rec, TextureID id, bool dim) {
  Texture texture = a_texture(id);
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = rec;
  Vector2 origin = (Vector2){0,0};
  float rotation = 0;
  Color tint = WHITE;
  if (dim) {
    tint = LIGHTGRAY;
  }
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}
void dr_texture_strech(Rectangle rec, TextureID id) {
  Texture texture = a_texture(id);
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = rec;
  Vector2 origin = (Vector2){0,0};
  float rotation = 0;
  Color tint = WHITE;
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}
/// keep the image the same size
void dr_texture_keep_opt_dim(Rectangle rec, TextureID id, bool dim) {
  Texture texture = a_texture(id);
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = rel_keep(srcrec, rec);
  Vector2 origin = (Vector2){0,0};
  float rotation = 0;
  Color tint = WHITE;
  if (dim) {
    tint = DARKGRAY;
  }
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}
void dr_texture_keep(Rectangle rec, TextureID id) {
  Texture texture = a_texture(id);
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = rel_keep(srcrec, rec);
  Vector2 origin = (Vector2){0,0};
  float rotation = 0;
  Color tint = WHITE;
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}
void dr_button_to_left_top(Rectangle rec, TextureID id) {
  Texture texture = a_texture(id);
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = (Rectangle){rec.x,rec.y,texture.width, texture.height};
  Vector2 origin = (Vector2){0,0};
  float rotation = 0;
  Color tint = WHITE;
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}
void dr_button_img(float left, float top, float right, float bottom, TextureID id) {
  Rectangle btn_rec = rel_rec(left,top,right,bottom);

  dr_texture_strech(btn_rec, id);
  //dr_button_to_left_top(btn_rec, id);
  //dr_texture_keep(btn_rec, id);
}
void dr_texture_rotated(TextureID id, Vector2 position, float rotation) {
  Texture texture = a_texture(id);
  float xh = texture.width/2;
  float yh = texture.height/2;
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = (Rectangle){position.x,position.y,texture.width, texture.height};
  Vector2 origin = (Vector2){xh,yh};
  //float rotation = 0;
  Color tint = WHITE;
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}
void dr_texture_rotated_fade_in(TextureID id, Vector2 position, float rotation, float progress) {
  Texture texture = a_texture(id);
  float xh = texture.width/2;
  float yh = texture.height/2;
  Rectangle srcrec = (Rectangle){0,0,texture.width, texture.height};
  Rectangle dstrec = (Rectangle){position.x,position.y,texture.width, texture.height};
  Vector2 origin = (Vector2){xh,yh};
  //float rotation = 0;
  Color tint = fade(WHITE, progress);
  draw_texture_pro(texture, srcrec, dstrec, origin, rotation, tint);
}

#endif   // DR_IMPLEMENTATION
#endif   //_DR_H_

