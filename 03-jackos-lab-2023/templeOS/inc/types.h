#ifndef __JOS_INC_TYPES_H__
#define __JOS_INC_TYPES_H__

// Useful to have the status codes here (not mandatory)
#include <status.h>

// Unsigned home types
typedef unsigned char   uint8_t;
typedef unsigned short  uint16_t;
typedef unsigned int    uint32_t;
typedef unsigned long   uint64_t;
typedef uint64_t        size_t;

// Memory address type
typedef uint8_t         memaddr_t;
typedef uint8_t         physaddr_t;

// boolean type
typedef enum {
    false,
    true
} bool;

// null pointer
#define NULL ((void *)0)

#define MAX_UINT8   0xFF
#define MAX_UINT16  0xFFFF
#define MAX_UINT32  0xFFFFFFFF
#define MAX_UINT64  0xFFFFFFFFFFFFFFFF

#define MIN_INT     0x80000000
#define MAX_INT     0x7FFFFFFF

#endif
