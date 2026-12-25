#ifndef GAME_UNIT_H
#define GAME_UNIT_H
// For the inline functions of the original's headers of which retail has a copy behind the ordinary functions of the unit game. The unit
// defines UNIT_COPIES: then the headers have them inline, and the compiler writes the copies in the order of the definitions. The other
// units take them from there. While the parts are compiled one by one, some parts have them as ordinary functions. Those that are not
// yet in a header are marked with UNIT_INLINE.
#ifdef WHOLE_UNIT
#define UNIT_INLINE inline
#else
#define UNIT_INLINE
#endif

#endif
