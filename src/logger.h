#ifdef    DEFINE_IMPLEMENTATION
#define LOGGER_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _LOGGER_H_
#define    _LOGGER_H_
// logger interface
#include "stdio.h"

// :macro
#define LOG(OBJ) 
#define LOG_M(M) printf(#M " = %s", M); fflush(stdout)
#define LOG_F(F) printf(#F " = %f\n", F)
#define LOG_I(I) printf(#I " = %d", I)
#define LOG_U(I) printf(#I " = %zu\n", I); fflush(stdout)
#define LOG_XY(OBJ) printf(#OBJ " = (x=%f, y=%f)\n", OBJ.x, OBJ.y)
#define LOG_XYWH(OBJ) printf(#OBJ " = (x=%f, y=%f, w=%f, h=%f)\n", OBJ.x, OBJ.y, OBJ.width, OBJ.height)
// :types
// typedef struct sStruct { int a; } Struct;

// :glob
// extern Struct s_empty;

// :face
// :fStruct
// Struct s_new();



#ifdef      LOGGER_IMPLEMENTATION
// logger implementation


// :imacro
// #define SOMETHING2 2

// :itypes
// typedef struct sStruct2 { int a; } Struct2;

// :iglob
// Struct s_empty = {0};

// :impl
// :iStruct
// Struct s_new() { return s_empty; }

#endif   // LOGGER_IMPLEMENTATION
#endif   //_LOGGER_H_

