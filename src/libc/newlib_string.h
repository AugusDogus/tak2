/* Adapted from newlib 1.8.2 (BSD-style licences, see its COPYING.NEWLIB): the parts of _ansi.h, stddef.h, limits.h,
 * ctype.h, errno.h and reent.h that the string functions and strtoul need. */
#ifndef NEWLIB_STRING_H
#define NEWLIB_STRING_H

#define _AND ,
#define _CONST const
#define _PTR void *
#define _DEFUN(name, arglist, args) name(args)

typedef unsigned int size_t;
#define NULL 0

#define LONG_MAX 2147483647L
#define ULONG_MAX 4294967295UL

#define _U 01
#define _L 02
#define _N 04
#define _S 010

extern const char _ctype_[];

#define isalpha(c) ((_ctype_ + 1)[(unsigned)(c)] & (_U | _L))
#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & _U)
#define isdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & _N)
#define isspace(c) ((_ctype_ + 1)[(unsigned)(c)] & _S)
#define tolower(c) ({ int __x = (c); isupper(__x) ? (__x - 'A' + 'a') : __x; })

#define ERANGE 34

/* Only the first member is used here. */
struct _reent {
    int _errno;
};
extern struct _reent *_impure_ptr;
#define _REENT _impure_ptr

#endif
