#ifndef GAME_UNIT_H
#define GAME_UNIT_H
// For the inline functions of the original's headers of which retail has a copy behind the ordinary functions of a unit. In the unit
// they are inline and the compiler places the copies; the parts, which are compiled one by one, define them as ordinary functions.
#ifdef WHOLE_UNIT
#define UNIT_INLINE inline
#else
#define UNIT_INLINE
#endif

#endif
