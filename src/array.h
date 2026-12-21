#ifdef    DEFINE_IMPLEMENTATION
#define ARRAY_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _ARRAY_H_
#define    _ARRAY_H_
// array interface
#include "noutil.h"

// :macro
// #define SOMETHING 1

// :types
// typedef struct sStruct { int a; } Struct;

#define DEFINE_ARRAY(ITEM_TYPE, CAPACITY) struct { ITEM_TYPE items[CAPACITY]; u count; }

#define for_i(a) for (u i=0; i<(a)->count; i++)
#define ARRAY_LEN(array) (sizeof(array)/sizeof(array[0]))
#define arr_capacity(a) ARRAY_LEN(a->items)
#define arr_push(a, item) do { \
  if ( (a)->count < arr_capacity((a)) ) { \
    (a)->items[(a)->count++] = (item); \
  } \
} while (0)
#define arr_delete_at(a, index) do { \
  if ( (a)->count > 0 ) { \
    (a)->count -= 1; \
  } \
  for (u idx = index; idx < (a)->count; ++idx) { \
    (a)->items[idx] = (a)->items[idx+1];\
  } \
} while (0)
#define arr_i(a, i) &(a)->items[i]

// :glob
// extern Struct s_empty;

// :face
// :fStruct
// Struct s_new();



#ifdef      ARRAY_IMPLEMENTATION
// array implementation


// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :iStruct
// Struct s_new() { return s_empty; }

#endif   // ARRAY_IMPLEMENTATION
#endif   //_ARRAY_H_

