/* SN's changes to newlib 1.8.2's stdio/local.h (see COPYING.NEWLIB of that release: BSD-style licences), after
 * emoose/re4 (CC0): stdio never allocates, so there are no buffers to free, and _sn_sinit sets it up. */
#ifndef SN_LOCAL_H
#define SN_LOCAL_H

#define __sinit __sinit_newlib /* local.h's prototype; SN's function is called without one */
#include "local.h"
#undef __sinit
#define __sinit _sn_sinit
extern void _sn_sinit ();

#undef FREEUB
#define FREEUB(fp) {}
#undef FREELB
#define FREELB(fp) {}

extern int write ();

#endif
