/* Runs the global constructors.
   Adapted from GCC 2.95.3 (gcc/libgcc2.c and gcc/gbl-ctors.h), GPL-2.0-or-later with the libgcc exception.
   Copyright (C) 1989, 91-98, 1999 Free Software Foundation, Inc.

   GNU CC is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2, or (at your option) any later version. As a special
   exception, linking this library with other files compiled with GCC does not by itself cause the resulting executable to
   be covered by the GNU General Public License. */

typedef void (*func_ptr) (void);

extern func_ptr __CTOR_LIST__[];
extern func_ptr __DTOR_LIST__[];

/* A static of __do_global_dtors. Retail kept it when it dropped the function.  */
static func_ptr *p __attribute__ ((unused)) = __DTOR_LIST__ + 1;

#if 0 // not in retail
/* Run all the global destructors on exit from the program.  */

void
__do_global_dtors ()
{
  while (*p)
    {
      p++;
      (*(p-1)) ();
    }
}
#endif

/* Make sure the exit routine is pulled in to define the globals as
   bss symbols, just in case the linker does not automatically pull
   bss definitions from the library.  */

extern int _exit_dummy_decl;
int *_exit_dummy_ref = &_exit_dummy_decl;

/* Run all the global constructors on entry to the program.  */

void
__do_global_ctors ()
{
  unsigned long nptrs = (unsigned long) __CTOR_LIST__[0];
  unsigned i;
  if (nptrs == (unsigned long)-1)
    for (nptrs = 0; __CTOR_LIST__[nptrs + 1] != 0; nptrs++);
  for (i = nptrs; i >= 1; i--)
    __CTOR_LIST__[i] ();
}

/* Subroutine called automatically by `main'.
   Compiling a global function named `main'
   produces an automatic call to this function at the beginning. */

void
__main ()
{
  /* Support recursive calls to `main': run initializers just once.  */
  static int initialized;
  if (! initialized)
    {
      initialized = 1;
      __do_global_ctors ();
    }
}
