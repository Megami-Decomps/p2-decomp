#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/* The parts of a unit not yet in C, from asm/<game>/nonmatchings/<unit>/ (ASM_DIR, set per unit by
   build.ninja). With -fno-unit-at-a-time GCC writes functions and top-level asm in source order, so
   each section keeps the order of the original. Both return to the section GCC was in. */
#define INCLUDE_ASM(NAME) \
    __asm__(".section .text\n.set push\n.set noat\n.set noreorder\n.include \"" ASM_DIR "/" #NAME ".s\"\n" \
            ".set pop\n.previous\n")
#define INCLUDE_DATA(NAME) __asm__(".include \"" ASM_DIR "/" #NAME ".s\"\n")

/* A C string need not leave trailing padding before the next fixed-slot asm string. */
#define ALIGN_DATA_STR4() __asm__(".section .rodata.str1.4, \"a\"\n.align 2\n.previous\n")

/* Fixed-slot float literals in a data unit must not be merged by the linker. */
#define INCLUDE_DATA_CST4() __asm__(".section .rodata.cst4, \"a\"\n.previous\n")
__asm__(".include \"build/include/labels.inc\"\n");

#endif
