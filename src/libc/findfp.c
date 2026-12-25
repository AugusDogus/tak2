/* From newlib 1.8.2 (see COPYING.NEWLIB of that release: BSD-style licences); SN's changes after emoose/re4 (CC0) */
/* No user fns here.  Pesch 15apr92. */

/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "sn_local.h"

FILE _sn_iobf[10];
struct _glue _sn_stat_g;

static void
snstd (FILE *ptr, int flags, int file, struct _reent *data)
{
  ptr->_p = 0;
  ptr->_r = 0;
  ptr->_w = 0;
  ptr->_flags = flags;
  ptr->_file = file;
  ptr->_bf._base = 0;
  ptr->_lbfsize = 0;
  ptr->_cookie = ptr;
  ptr->_read = __sread;
  ptr->_write = __swrite;
  ptr->_seek = __sseek;
  ptr->_close = __sclose;
  ptr->_data = data;
}

/*
 * __sinit() is called whenever stdio's internal variables must be set up.
 */

void
__sinit (s)
     struct _reent *s;
{
  /* make sure we clean up on exit */
  s->__cleanup = _cleanup_r;	/* conservative */
  s->__sdidinit = 1;

  snstd (s->__sf + 0, __SRD, 0, s);
  snstd (s->__sf + 1, __SWR | __SLBF, 1, s);
  snstd (s->__sf + 2, __SWR | __SNBF, 2, s);

  s->__sglue._next = &_sn_stat_g;
  s->__sglue._niobs = 3;
  s->__sglue._iobs = &s->__sf[0];
  _sn_stat_g._next = NULL;
  _sn_stat_g._niobs = 10;
  _sn_stat_g._iobs = _sn_iobf;
}

/* The message of SN's fopen, which is not in retail.  */
_CONST char _sn_fopen_error[] = "\nfopen error:  **too many open streams**\n";

/*
 * exit() calls _cleanup() through *__cleanup, set whenever we
 * open or buffer a file.  This chicanery is done so that programs
 * that do not use stdio need not link it all in.
 *
 * The name `_cleanup' is, alas, fairly well known outside stdio.
 */

void
_cleanup_r (ptr)
     struct _reent *ptr;
{
  /* (void) _fwalk(fclose); */
  (void) _fwalk (ptr, fflush);	/* `cheating' */
}
