#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"
#include "compiler.h"
#include "p2_structs.h"
#include "psp_types.h"

#define NULL ((void *)0)

/* uncached mirror of a RAM or VRAM address; native builds define it as the plain address */
#ifndef UNCACHED
#define UNCACHED(addr) ((addr) | 0x40000000)
#endif

#endif
