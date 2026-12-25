/* The end of the program: SN's _exit traps into the debugger with an invalid instruction.
   The function follows emoose/re4 (src/lib/_exit.c, CC0-1.0); the variable is from GCC 2.95.3 (gcc/libgcc2.c, L_exit),
   GPL-2.0-or-later with the libgcc exception. */

/* __main.c refers to it, so that the exit routine is linked.  */
int _exit_dummy_decl __attribute__ ((aligned (8))) = 0;	/* prevent compiler & linker warnings */

void
_exit (int status)
{
  __asm__ (".long 0");
}
