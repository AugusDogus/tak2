/* Called through the table entry of a pure virtual function.
   Adapted from GCC 2.95.3 (gcc/libgcc2.c), GPL-2.0-or-later with the libgcc exception.
   Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

   GNU CC is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2, or (at your option) any later version. As a special
   exception, linking this library with other files compiled with GCC does not by itself cause the resulting executable to
   be covered by the GNU General Public License. */

extern void __terminate ();

void
__pure_virtual ()
{
  __terminate ();
}
