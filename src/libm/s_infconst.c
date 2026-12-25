/* From newlib 1.8.2, newlib/libm/math/s_infconst.c (see COPYING.NEWLIB of that release: BSD-style licences). */
/* Infinity as a constant value.   This is used for HUGE_VAL.
 * Added by Cygnus Support.
 */

#include <math.h>

const union __dmath __infinity = { { 0x7ff00000, 0 } };
