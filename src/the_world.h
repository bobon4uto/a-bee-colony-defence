#ifdef    DEFINE_IMPLEMENTATION
#define THE_WORLD_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _THE_WORLD_H_
#define    _THE_WORLD_H_
// the_world interface

#include "noutil.h"
#include "rayinc.h"

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;
typedef enum {
  ENEMY_MITE,
  ENEMY_BEAR,
} EnemySpecies;

// :glob
// extern Struct s_empty;

// :face
// :fTheWorld
void the_world_update();
void the_world_draw();
void the_world_init();
void the_wold_call_bee_workers(u i);
Vector2 hex_get_pos(u id);
bool the_world_has_dorm();
bool the_world_has_tower();
bool the_world_has_two_banks();
bool the_world_enemies_are_on_the_field();
// :fEnemy
void enemy_spawn(EnemySpecies es);
Vector2 enemy_get_pos();
void spawn_mite();
void spawn_wasp();
void spawn_red_wasp();
void spawn_bird();
void spawn_bear_paw(bool right);


#ifdef      THE_WORLD_IMPLEMENTATION
// the_world implementation

#include "game_state.h"
#include "array.h"
#include "player.h"
#include "assets.h"
#include "dr.h"
#include "input.h"
#include "building.h"
#include "logger.h"
#include "memath.h"
#include "wave_spawn.h"
#include "timer.h"

// :imacro
#define MAX_BEES 1000
#define BEE_RADIUS 60
#define BEE_ROTATE_SPEED 2
#define BEE_MOVE_SPEED 1
#define MAX_HEXES 75
#define MAX_ENEMIES 100
#define HEX_RADIUS 60
#define HEX_LINE_NUM 5
// :itypes
// typedef struct sStruct2 { int a; } Struct2;
typedef enum {
  BEE_WORKER,
  BEE_DRONE,
} BeeKind;
typedef enum {
  ATTACK_FRIENDLY,
  ATTACK_ENEMY,
} AttackKind;
typedef enum {
  DRIP_EDGY,
  DRIP_SWAGGY,
  DRIP_AURA,
  DRIP_COUNT,
} Drip;
typedef struct sBee {
  Vector2 position;
  Vector2 fire_dir;
  Timer fire_timer;
  float rotation;
  float rotate_by;
  float hp;
  BeeKind kind;
  Drip drip;
  u target_hex;
  bool busy, freed, fired;
} Bee;

typedef DEFINE_ARRAY(Bee, MAX_BEES) BeeArray;


typedef struct sHex {
  Vector2 position;
  TextureID texture_id;
  u id;
  Building building;
  u builders_working;
  u harvesters_working;
  bool targeted, want_builders, want_harvesters, first_harvest;

} Hex;

typedef DEFINE_ARRAY(Hex, MAX_HEXES) HexArray;


typedef enum {
  EK_ATTTACK_BEE,
  EK_ATTTACK_BUILDING,
  EK_ATTTACK_ALL,
} EnemyKind;
typedef struct sEnemy {
  Vector2 position;
  Vector2 target_pos;
  float target_radius;
  float radius;
  float rotation;
  EnemyKind kind;
  float hp;
  float speed;
  float rotation_speed;
  float attack_damage;
  Timer attack_timer;
  Timer retarget_timer;
  Timer entarence_timer;
  TextureID texture_id;
  bool freed;
} Enemy;

typedef DEFINE_ARRAY(Enemy, MAX_ENEMIES) EnemyArray;


typedef struct sTheWorld {
  BeeArray bees;
  HexArray hexes;
  EnemyArray enemies;
} TheWorld;

// :iglob
// Struct s_empty = {0};
TheWorld the_world = {0};
Vector2 point = {0};
u workers_called_on = MAX_HEXES;
bool the_line_is_set = false;
Vector2 the_line_p1 = {0,0};
Vector2 the_line_p2 = {0,0};
// check_collision_circle_line(Vector2 center, float radius, Vector2 p1, Vector2 p2)

// :iface
void hex_accept_work(Hex* hex);
void hex_accept_attack(Hex* hex, AttackKind kind, u damage);
void the_world_let_there_be_bee(Bee bee);
void hit_enemies_on_the_line(float damage);

// :impl
// :iBee
Bee bee_drone(u pos) {
  Bee bee = {0};

  bee.hp= 50;
  bee.position = the_world.hexes.items[pos].position;
  bee.target_hex = get_random_value(11, 13);
  bee.rotate_by = BEE_ROTATE_SPEED;
  bee.kind = BEE_DRONE;
  bee.drip = (Drip)get_random_value(0, DRIP_COUNT - 1);

  return bee;
}
Bee bee_worker(u pos) {
  Bee bee = {0};

  bee.hp= 100;
  bee.position = the_world.hexes.items[pos].position;
  bee.target_hex = pos;
  bee.rotate_by = BEE_ROTATE_SPEED;
  bee.kind = BEE_WORKER;
  bee.drip = (Drip)get_random_value(0, DRIP_COUNT - 1);

  return bee;
}
void bee_update(Bee* bee) {
  if (bee->freed) {
    return;
  }
  Input input = input_get();
  if (bee->fired) {
        //bee->freed = true;
    const float fly_speed = 50;
    bee->position = vector2_move_towards(bee->position, vector2_add(bee->position, vector2_scale(bee->fire_dir,fly_speed) ), fly_speed);
    if (timer_check(&bee->fire_timer)) {
      bee->freed = true;
    }

    return;
  }
  if (!the_line_is_set) {
    the_line_p1 = (Vector2){0,0};
    the_line_p2 = (Vector2){0,0};
  }
  if (bee->kind == BEE_DRONE && input.state == IS_DO_ATTACK) {
    Vector2 to_target = vector2_subtract(input.pointer, bee->position);
    bee->rotation = vector2_angle((Vector2){0,1}, to_target )* 180 / M_PI;
    if (!the_line_is_set) {
      the_line_p1 = bee->position;
      the_line_p2 = vector2_add( bee->position, vector2_scale(vector2_normalize(to_target), 5000) );
      the_line_is_set = true;
      if (input.action == IA_ATTACK) {
        bee->fired = true;
        bee->fire_dir = vector2_normalize(to_target);
        bee->fire_timer = timer_set(1);
        // printf("FREEING BEE\n"); fflush(stdout);
        hit_enemies_on_the_line(10);
        // check_collision_circle_line(Vector2 center, float radius, Vector2 p1, Vector2 p2)

      }
    }

    return;
  }





  if (bee->kind == BEE_WORKER) {
    u builder_i = MAX_HEXES;
    u harvester_i = MAX_HEXES;

    u builders_applied   = MAX_BEES;
    u harvesters_applied = MAX_BEES;

    for_i(&the_world.hexes) {
      Hex* hex = &the_world.hexes.items[i];
      if (hex->want_builders) {
        if (hex->builders_working < builders_applied) {
          builder_i = i;
          builders_applied = hex->builders_working;
        }
      }
      if (hex->want_harvesters) {
        if (hex->harvesters_working < harvesters_applied) {
          harvester_i = i;
          harvesters_applied = hex->harvesters_working;
        }
      }
    }
    if (builders_applied > 3 && harvesters_applied != MAX_BEES) {
      // if (harvesters_applied != MAX_BEES) {
      //   printf("HARvset\n"); fflush(stdout);
         bee->target_hex = harvester_i;
      // }
    } else if (builders_applied != MAX_BEES) {
      bee->target_hex = builder_i;
    }
  }





  Hex* hex = &the_world.hexes.items[bee->target_hex];
  hex->builders_working += 1;
  hex->harvesters_working += 1;
  if ( check_collision_circles( hex->position, HEX_RADIUS, bee->position, BEE_RADIUS ) ) {
    switch (bee->kind) {
      case BEE_WORKER: hex_accept_work(hex); break;
      case BEE_DRONE:  hex_accept_attack(hex, ATTACK_FRIENDLY, 1); break;
    }

    if ( !check_collision_point_circle( hex->position, bee->position, BEE_RADIUS*0.4 ) ) {
       Vector2 to_target = vector2_subtract(hex->position, bee->position);
       bee->position = vector2_add(bee->position, vector2_scale( vector2_normalize(to_target), BEE_MOVE_SPEED ));
    }
  } else {
     Vector2 facing = vector2_negate( vector2_rotate((Vector2){0,1}, bee->rotation * M_PI/180) );
     Vector2 to_target= vector2_subtract(hex->position, bee->position);
     float angle_to_target = vector2_angle(facing, to_target);
     if (angle_to_target > 0.1) {
       bee->rotate_by = BEE_ROTATE_SPEED;
     } else if (angle_to_target < -0.1) {
       bee->rotate_by = -BEE_ROTATE_SPEED;
     }
     //facing = vector2_negate( vector2_rotate((Vector2){0,1}, bee->rotation * M_PI/180) );
     bee->position = vector2_add(bee->position, vector2_scale( vector2_normalize(facing), BEE_MOVE_SPEED*4 ));
  }
    //Vector2 facing = vector2_negate( vector2_rotate((Vector2){0,1}, bee->rotation * M_PI/180) );
    //Vector2 to_target= vector2_subtract(hex->position, bee->position);
    //float angle_to_target = vector2_angle(facing, to_target);
    //if (angle_to_target > 0.1) {
  bee->rotation += bee->rotate_by;




    // } else if (angle_to_target < -0.1) {
    //   bee->rotation -= 2;
    // }
    // //facing = vector2_negate( vector2_rotate((Vector2){0,1}, bee->rotation * M_PI/180) );
    // bee->position = vector2_add(bee->position, facing);
}
void hit_enemies_on_the_line(float damage) {
  for_i (&the_world.enemies) {
    Enemy* e = &the_world.enemies.items[i];
    if ( check_collision_circle_line(e->position, e->radius, the_line_p1, the_line_p2) ) {
      e->hp -= damage;
      if (e->hp <= 0) {
        e->freed = true;
      }
    }
  }

}
void bee_draw(Bee* bee) {
  if (bee->freed) {
    return;
  }

  // TEXTURE_BEE_BASIC
  // TEXTURE_BEE_WORKER_DEBUG
  // TEXTURE_BEE_ATTACKER_DEBUG
   //  TEXTURE_BEE_DRONE_AURA
   //  TEXTURE_BEE_DRONE_EDGY
   //  TEXTURE_BEE_DRONE_SWAGGY
   //  TEXTURE_BEE_WORKER_AURA
   //  TEXTURE_BEE_WORKER_EDGY
   //  TEXTURE_BEE_WORKER_SWAGGY
  TextureID texture = TEXTURE_BEE_BASIC;
  switch (bee->drip) {
    case DRIP_EDGY: {
      switch (bee->kind) {
        case BEE_WORKER: texture = TEXTURE_BEE_WORKER_EDGY; break;
        case BEE_DRONE:  texture = TEXTURE_BEE_DRONE_EDGY; break;
      }
    } break;
    case DRIP_SWAGGY: {
      switch (bee->kind) {
        case BEE_WORKER: texture = TEXTURE_BEE_WORKER_SWAGGY; break;
        case BEE_DRONE:  texture = TEXTURE_BEE_DRONE_SWAGGY; break;
      }
    } break;
    case DRIP_AURA: {
      switch (bee->kind) {
        case BEE_WORKER: texture = TEXTURE_BEE_WORKER_AURA; break;
        case BEE_DRONE:  texture = TEXTURE_BEE_DRONE_AURA; break;
      }
    } break;
    default: break;
  }
  dr_texture_rotated(texture, bee->position, bee->rotation);
  //draw_circle_v(bee->position, 10, RED);
}



// :iHex
void hex_update(Hex* hex) {
  (void)hex;
  Input input = input_get();

  hex->harvesters_working = 0;
  hex->builders_working = 0;
  hex->targeted = check_collision_point_circle(input.pointer, hex->position, HEX_RADIUS-10);
  if (hex->targeted && hex->building.kind == BUILDING_CANCEL && input.state == IS_DO_BUILD && input.action == IA_BUILD) {

    player_pay(input.build_choose[input.trying_to_build].cost);
    hex->building = building_start_build(input.trying_to_build);
    input_switch_state(IS_NORMAL);
  }

  bool want_builders = hex->building.build_progress < 1.0f;

  hex->want_builders = false;
  hex->want_harvesters = false;
  if (want_builders) {
    hex->want_builders = true;
  } else if (hex->building.kind == BUILDING_BANK) {
    hex->want_harvesters = true;
  } else if (hex->building.kind == BUILDING_DORM) {
    if (timer_check(&hex->building.bee_spawn)) {
      the_world_let_there_be_bee( bee_worker(hex->id) );
    }
  } else if (hex->building.kind == BUILDING_TOWER) {
    if (timer_check(&hex->building.bee_spawn)) {
      the_world_let_there_be_bee( bee_drone(hex->id) );
    }
  }



}
Vector2 hex_get_pos(u id) {
  return the_world.hexes.items[id].position;
}
void hex_draw(Hex* hex) {
  Color outer_color = {255,80,0,255};
  Color inner_color = ORANGE;
  if (hex->targeted) {
    inner_color.r -= 50;
    inner_color.g -= 50;
  }
  draw_ring(hex->position, 0, HEX_RADIUS, 0, 360, 6, inner_color);
  draw_ring(hex->position, HEX_RADIUS-5, HEX_RADIUS, 0, 360, 6, outer_color);
  bool dim = hex->building.build_progress < 1.0f;
  dr_texture_keep_opt_dim(rec_from_circle(hex->position, HEX_RADIUS), building_get_texture_id(hex->building), dim);
  if (dim) {
    draw_circle_sector(hex->position, HEX_RADIUS-5, 0, 360*hex->building.build_progress, 6, fade(GRAY,0.5));
  } else {
    if (hex->building.kind==BUILDING_BANK) {
      float progress = timer_progress(hex->building.honey_timer);
      draw_circle_sector(hex->position, HEX_RADIUS-5, 0, 360*progress, 6, fade(RED,0.5));
    } else if (hex->building.kind==BUILDING_DORM || hex->building.kind==BUILDING_TOWER ) {
      float progress = timer_progress(hex->building.bee_spawn);
      draw_circle_sector(hex->position, HEX_RADIUS-5, 0, 360*progress, 6, fade(RED,0.5));

    }
  }
  //dr_texture_keep_opt_dim(Rectangle rec, TextureID id, bool dim) {
  //draw_circle_v(hex->position, HEX_RADIUS, ORANGE);
}
void hex_bank_accept_work(Hex* hex) {
  if (hex->first_harvest) {
    player_increase_max_honey(1);
    hex->first_harvest = false;
  }
  if ( timer_check(&hex->building.honey_timer) ) {
    player_add_honey(1);
  }
}
void hex_accept_work(Hex* hex) {
  if ( hex->building.build_progress < 1.0f ) {
    hex->building.build_progress += time_one_frame()/10;
  } else {
    switch (hex->building.kind) {
      case BUILDING_BANK: hex_bank_accept_work(hex); break;
      case BUILDING_CANCEL: break;
      case BUILDING_DORM: break;
      case BUILDING_TOWER: break;
      default: break;
    }
  }
}
void hex_accept_attack(Hex* hex, AttackKind kind, u damage) {
  (void)hex;
  (void)kind;
  (void)damage;
}
// :iEnemy
void enemy_spawn_by(Enemy e) {
  arr_push(&the_world.enemies, e);
}
void spawn_bird() {
  Enemy e = {0};
  e.position = (Vector2) {
    get_random_value(260,360),
    get_random_value(-180,180),
  };
  e.hp = 45;
  e.entarence_timer = timer_set(1);
  e.target_pos = (Vector2){0};
  e.target_radius = BEE_RADIUS;
  e.radius = BEE_RADIUS*2;
  e.rotation = 180;
  e.kind = EK_ATTTACK_ALL;
  e.speed = u_to_f(BEE_MOVE_SPEED)*2;
  e.rotation_speed = u_to_f(BEE_ROTATE_SPEED)*2;
  e.attack_damage = 60;
  e.attack_timer = timer_set(1);
  e.retarget_timer = timer_set(1);
  e.texture_id = TEXTURE_ENEMY_BIRD_BEE_EATER;
  e.freed = false;
  enemy_spawn_by(e);
}
void spawn_mite() {
  Enemy e = {0};
  e.position = (Vector2) {
    get_random_value(260,360),
    get_random_value(-180,180),
  };
  e.hp = 5;
  e.entarence_timer = timer_set(1);
  e.target_pos = (Vector2){0};
  e.target_radius = BEE_RADIUS;
  e.radius = BEE_RADIUS;
  e.rotation = 180;
  e.kind = EK_ATTTACK_BEE;
  e.speed = u_to_f(BEE_MOVE_SPEED)/2.0f;
  e.rotation_speed = u_to_f(BEE_ROTATE_SPEED)/2.0f;
  e.attack_damage = 20;
  e.attack_timer = timer_set(1);
  e.retarget_timer = timer_set(1);
  e.texture_id = TEXTURE_ENEMY_MITE;
  e.freed = false;
  enemy_spawn_by(e);
}
void spawn_wasp() {
  Enemy e = {0};
  e.position = (Vector2) {
    get_random_value(-180,180),
    get_random_value(-360,-260),
  };
  e.hp = 15;
  e.entarence_timer = timer_set(1);
  e.target_pos = (Vector2){0};
  e.target_radius = BEE_RADIUS;
  e.radius = BEE_RADIUS;
  e.rotation = 180;
  e.kind = EK_ATTTACK_BUILDING;
  e.speed = u_to_f(BEE_MOVE_SPEED);
  e.rotation_speed = u_to_f(BEE_ROTATE_SPEED);
  e.attack_damage = 10;
  e.attack_timer = timer_set(0.5);
  e.retarget_timer = timer_set(1);
  e.texture_id = TEXTURE_ENEMY_WASP;
  e.freed = false;
  enemy_spawn_by(e);
}
void spawn_red_wasp() {
  Enemy e = {0};
  e.position = (Vector2) {
    get_random_value(-180,180),
    get_random_value(-360,-260),
  };
  e.entarence_timer = timer_set(1);
  e.hp = 15;
  e.target_pos = (Vector2){0};
  e.target_radius = BEE_RADIUS;
  e.radius = BEE_RADIUS;
  e.rotation = 180;
  e.kind = EK_ATTTACK_BUILDING;
  e.speed = u_to_f(BEE_MOVE_SPEED);
  e.rotation_speed = u_to_f(BEE_ROTATE_SPEED);
  e.attack_damage = 50;
  e.attack_timer = timer_set(0.5);
  e.retarget_timer = timer_set(1);
  e.texture_id = TEXTURE_ENEMY_RED_WASP;
  e.freed = false;
  enemy_spawn_by(e);
}
void spawn_bear_paw(bool right) {
  Enemy e = {0};
  if (right) {
    e.position = (Vector2) {
      -180,
      -260,
    };
  } else {
    e.position = (Vector2) {
      180,
      -260,
    };
  }
  e.entarence_timer = timer_set(3);
  e.hp = 500;
  e.target_pos = (Vector2){0};
  e.target_radius = BEE_RADIUS;
  e.radius = 180;
  e.rotation = 180;
  e.kind = EK_ATTTACK_ALL;
  e.speed = u_to_f(BEE_MOVE_SPEED)/4;
  e.rotation_speed = u_to_f(BEE_ROTATE_SPEED);
  e.attack_damage = 100;
  e.attack_timer = timer_set(2);
  e.retarget_timer = timer_set(10);
  e.texture_id = TEXTURE_ENEMY_BEAR_PAW;
  e.freed = false;
  enemy_spawn_by(e);
}
Vector2 enemy_get_pos() {
  for_i (&the_world.enemies) {
    Enemy* e = &the_world.enemies.items[i];
    return e->position;
  }
  return (Vector2){0,0};
}
void enemy_spawn(EnemySpecies es) {
  switch (es) {
    case ENEMY_MITE: spawn_mite(); break;
    default: break;
  }
}
Vector2 find_closest_bee(Vector2 position, bool* is_found) {
  float distance = 999999;
  Vector2 pos = {0};
  *is_found = false;
  for_i(&the_world.bees) {
    Bee* bee = &the_world.bees.items[i];
    float bee_dist = vector2_distance_sqr(bee->position, position);
    if ( bee_dist < distance ) {
      distance = bee_dist;
      pos = bee->position;
      *is_found = true;
    }
  }
  return pos;
}
Vector2 find_closest_building(Vector2 position, bool* is_found) {
  float distance = 9999999;
  Vector2 pos = {0};
  *is_found = false;
  for_i(&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    if (hex->building.kind != BUILDING_CANCEL) {
      float hex_dist = vector2_distance_sqr(hex->position, position);
      if ( hex_dist < distance ) {
        distance = hex_dist;
        pos = hex->position;
        *is_found = true;
      }
    }
  }
  return pos;
}
bool is_game_over() {
  if (the_world.bees.count == 0) {

    bool is_found=false;
    find_closest_building((Vector2){0,0},&is_found);

    return !is_found;
  }
  // reasonable to say that after playtesting
  return false;
}
bool is_game_won() {
  return the_end_of_waves() && the_world.enemies.count == 0;
}

Vector2 find_closest_anything(Vector2 position) {
  bool bee_found = false;
  bool building_found = false;
  Vector2 closest_bee =      find_closest_bee(position,      &bee_found);
  Vector2 closest_building = find_closest_building(position, &building_found);


  if (!bee_found) {
    return closest_building;
  }
  if (!building_found) {
    return closest_bee;
  }

  if ( vector2_distance_sqr(closest_bee, position) < vector2_distance_sqr(closest_building, position) ) {
    return closest_bee;
  } else {
    return closest_building;
  }
}
void enemy_draw(Enemy* e) {
  if (!timer_maxed(e->entarence_timer)) {
    dr_texture_rotated_fade_in(e->texture_id, e->position, e->rotation, timer_progress(e->entarence_timer) );
    return;

  }
  if (e->freed) {
    return;
  }
  dr_texture_rotated(e->texture_id, e->position, e->rotation);
  //draw_circle_v(e->position,e->radius,fade(RED,0.8));
}
void damage_bee(Vector2 center, float radius, float damage) {
  for_i(&the_world.bees) {
    Bee* bee = &the_world.bees.items[i];
    if ( check_collision_circles(center, radius, bee->position, BEE_RADIUS) ) {
      bee->hp -= damage;
      if (bee->hp <= 0 ) {
        bee->freed = true;
      }
    }
  }

}
void damage_building(Vector2 center, float radius, float damage) {
  for_i(&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    if (hex->building.kind != BUILDING_CANCEL) {
      if ( check_collision_circles(center, radius, hex->position, HEX_RADIUS) ) {
        hex->building.hp -= damage;
        if (hex->building.hp <= 0 ) {
          hex->building = building_start_build(BUILDING_CANCEL);
        }
      }
    }
  }
}
void damage_anything(Vector2 center, float radius, float damage) {
  damage_bee(center, radius, damage);
  damage_building(center, radius, damage);

}
void enemy_update(Enemy* e) {
  timer_update(&e->entarence_timer);
  if (!timer_maxed(e->entarence_timer)) {
    return;
  }
  if (e->freed) {
    return;
  }
  bool is_found = true;
  if ( timer_check(&e->retarget_timer) ) {
    switch (e->kind) {
      case EK_ATTTACK_BEE: e->target_pos = find_closest_bee(e->position, &is_found); break;
      case EK_ATTTACK_BUILDING: e->target_pos = find_closest_building(e->position, &is_found); break;
      case EK_ATTTACK_ALL: e->target_pos = find_closest_anything(e->position); break;
    }
  }
  if ( timer_check(&e->attack_timer) ) {
    switch (e->kind) {
      case EK_ATTTACK_BEE:     damage_bee(e->position, e->radius, e->attack_damage); break;
      case EK_ATTTACK_BUILDING:damage_building(e->position, e->radius, e->attack_damage); break;
      case EK_ATTTACK_ALL:     damage_anything(e->position, e->radius, e->attack_damage); break;
    }
  }
  if ( check_collision_circles( e->target_pos, e->target_radius, e->position, e->radius) ) {
    if ( !check_collision_point_circle( e->target_pos, e->position, e->radius*0.4 ) ) {
       Vector2 to_target = vector2_subtract(e->target_pos, e->position);
       e->position = vector2_add(e->position, vector2_scale( vector2_normalize(to_target), e->speed));
    }
  } else {
     Vector2 facing = vector2_negate( vector2_rotate((Vector2){0,1}, e->rotation * M_PI/180) );
     Vector2 to_target= vector2_subtract(e->target_pos, e->position);
     float angle_to_target = vector2_angle(facing, to_target);
     if (angle_to_target > 0.1) {
       e->rotation += e->rotation_speed;
     } else if (angle_to_target < -0.1) {
       e->rotation -= e->rotation_speed;
     }
     //facing = vector2_negate( vector2_rotate((Vector2){0,1}, bee->rotation * M_PI/180) );
     e->position = vector2_add(e->position, vector2_scale( vector2_normalize(facing), e->speed*4 ));
  }

}


// :iTheWorld
void the_wold_call_bee_workers(u i) {
  workers_called_on = i;
}
void the_world_update() {

  if (is_game_over()) {
    input_switch_state(IS_DO_RETRY);
  }
  if ( is_game_won() ) {
    gs_win();
    //
    //input_switch_state(IS_DO_HAPPY);
  }

  for_i (&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    hex_update(hex);

  }
  for_i (&the_world.bees) {
    Bee* bee = &the_world.bees.items[i];
    bee_update(bee);
  }
  for_i (&the_world.enemies) {
    Enemy* e = &the_world.enemies.items[i];
    enemy_update(e);
  }



  the_line_is_set = false;
  for_i (&the_world.bees) {
    Bee* bee = &the_world.bees.items[i];
    if (bee->freed) {
       //printf("freeng bee %zu\n", i); fflush(stdout);
      arr_delete_at(&the_world.bees, i);
    }
    if (!(i < the_world.bees.count)) {
      break;
    }
  }
  for_i (&the_world.enemies) {
    Enemy* e = &the_world.enemies.items[i];
    if (e->freed) {
       //printf("freeng bee %zu\n", i); fflush(stdout);
      arr_delete_at(&the_world.enemies, i);
    }
    if (!(i < the_world.enemies.count)) {
      break;
    }
  }
  Input input = input_get();
  point = input.pointer;
  if (is_key_pressed(KEY_A)) {
    spawn_bear_paw(true);
  }
  if (is_key_pressed(KEY_Q)) {
    spawn_bear_paw(false);
  }
}
void the_world_draw_debug() {
  //draw_rectangle_v(point,(Vector2){10,10},RED);
  //draw_text(text_format("bees: %zu", the_world.bees.count), 10,10, 30, BLACK);
}

bool the_world_has_dorm() {
  for_i (&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    if (hex->building.kind == BUILDING_DORM ) return true;
  }
  return false;
}
bool the_world_enemies_are_on_the_field() {
  //LOG_U(the_world.enemies.count);
  return the_world.enemies.count > 0;
}
bool the_world_has_tower() {
  for_i (&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    if (hex->building.kind == BUILDING_TOWER) return true;
  }
  return false;
}
bool the_world_has_two_banks() {
  u bank_count = 0;
  for_i (&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    if (hex->building.kind == BUILDING_BANK) {
      bank_count+=1;
    }
    if (bank_count >= 2) {
      return true;
    }

  }
  return false;
}
void the_world_draw() {
  for_i (&the_world.hexes) {
    Hex* hex = &the_world.hexes.items[i];
    hex_draw(hex);
  }
  for_i (&the_world.bees) {

    Bee* bee = arr_i(&the_world.bees, i);
    bee_draw(bee);
  }
  for_i (&the_world.enemies) {
    Enemy* e = &the_world.enemies.items[i];
    enemy_draw(e);
  }


  if (input_get().state == IS_DO_ATTACK) {
    draw_line_ex(the_line_p1, the_line_p2, 10, fade(PURPLE,0.5) );
  }

  the_world_draw_debug();


}
void the_world_let_there_be_bee(Bee bee) {
  arr_push(&the_world.bees, bee);
}
void the_world_push_hex(Hex hex) {
  arr_push(&the_world.hexes, hex);
}
void the_world_init() {
  the_world.bees.count = 0;
  the_world.hexes.count = 0;
  the_world.enemies.count = 0;

  for (u i=0; i<MAX_HEXES;i++) {
    Hex hex= {0};
    hex.id = i;
    const u line_num = HEX_LINE_NUM;
    u x = i%line_num;
    u y = i/line_num;
    const float center_to_edge = HEX_RADIUS*1.7320508075688772/2;
    float start_offset = y%2==0 ? HEX_RADIUS/2+HEX_RADIUS: 0;
    const float start_x = -HEX_RADIUS*6;
    const float start_y = -HEX_RADIUS*6;
    hex.position = (Vector2){
      start_x+start_offset+x*HEX_RADIUS*3,
      start_y+y*center_to_edge,
    };
    hex.first_harvest = true;
    hex.building = building_start_build(BUILDING_CANCEL);

    the_world_push_hex(hex);



  }

  Bee first_worker = bee_worker(62);
  the_world_let_there_be_bee(first_worker);
  Bee first_drone = bee_drone(63);
  the_world_let_there_be_bee(first_drone);
  first_drone = bee_drone(64);
  the_world_let_there_be_bee(first_drone);
  the_world.hexes.items[51].building = building_start_build(BUILDING_BANK);
  the_world.hexes.items[51].building.build_progress = 1.0f;
  //spawn_mite();
  //spawn_wasp();
  //spawn_red_wasp();
  //spawn_bear_paw();
}


#endif   // THE_WORLD_IMPLEMENTATION
#endif   //_THE_WORLD_H_

