#ifndef LIBGCC2_H
#define LIBGCC2_H

/* Types for the 64-bit integer support routines.
   Adapted from GCC 2.95.3 (gcc/libgcc2.c), GPL-2.0-or-later with the libgcc exception.
   Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

   GNU CC is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2, or (at your option) any later version. As a special
   exception, linking this library with other files compiled with GCC does not by itself cause the resulting executable to
   be covered by the GNU General Public License. */

#define BITS_PER_UNIT 8

typedef unsigned int UQItype	__attribute__ ((mode (QI)));
typedef 	 int SItype	__attribute__ ((mode (SI)));
typedef unsigned int USItype	__attribute__ ((mode (SI)));
typedef		 int DItype	__attribute__ ((mode (DI)));
typedef unsigned int UDItype	__attribute__ ((mode (DI)));

typedef int word_type __attribute__ ((mode (__word__)));

#define SI_TYPE_SIZE (sizeof (SItype) * BITS_PER_UNIT)

struct DIstruct {SItype high, low;};

/* We need this union to unpack/pack DImode values, since we don't have
   any arithmetic yet.  Incoming DImode parameters are stored into the
   `ll' field, and the unpacked result is read from the struct `s'.  */

typedef union
{
  struct DIstruct s;
  DItype ll;
} DIunion;

#endif
