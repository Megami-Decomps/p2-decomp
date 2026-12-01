#ifndef COMPILER_H
#define COMPILER_H

/* MIPS break with a code, for a break the compiler does not emit itself. A break 7 after a div is
   GCC's divide-by-zero check: write the division. */
#define BREAK(code) __asm__ volatile("break " #code)

#endif
