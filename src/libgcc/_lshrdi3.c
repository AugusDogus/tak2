/* 64-bit logical shift right.
   Adapted from GCC 2.95.3 (gcc/libgcc2.c), GPL-2.0-or-later with the libgcc exception.
   Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

   GNU CC is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2, or (at your option) any later version. As a special
   exception, linking this library with other files compiled with GCC does not by itself cause the resulting executable to
   be covered by the GNU General Public License. */

#include "libgcc2.h"

DItype
__lshrdi3 (DItype u, word_type b)
{
  DIunion w;
  word_type bm;
  DIunion uu;

  if (b == 0)
    return u;

  uu.ll = u;

  bm = (sizeof (SItype) * BITS_PER_UNIT) - b;
  if (bm <= 0)
    {
      w.s.high = 0;
      w.s.low = (USItype)uu.s.high >> -bm;
    }
  else
    {
      USItype carries = (USItype)uu.s.high << bm;
      w.s.high = (USItype)uu.s.high >> b;
      w.s.low = ((USItype)uu.s.low >> b) | carries;
    }

  return w.ll;
}
