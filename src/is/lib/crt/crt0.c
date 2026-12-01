#include "include_asm.h"

INCLUDE_ASM(__do_global_dtors_aux);
INCLUDE_ASM(frame_dummy);
INCLUDE_ASM(module_start);
INCLUDE_ASM(_main);
INCLUDE_ASM(module_stop);
