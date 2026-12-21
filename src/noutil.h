#ifdef    DEFINE_IMPLEMENTATION
#define NOUTIL_IMPLEMENTATION
#undef    DEFINE_IMPLEMENTATION
#endif // DEFINE_IMPLEMENTATION
#ifndef    _NOUTIL_H_
#define    _NOUTIL_H_
// noutil interface


#include <stdint.h> // for uint8_t uint16_t uint32_t uint64_t
                    // for  int8_t  int16_t  int32_t  int64_t
#include <stddef.h> // for size_t
#include <stdbool.h> // for bool

typedef size_t     u;

typedef uint8_t   u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t    i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

#endif   //_NOUTIL_H_

