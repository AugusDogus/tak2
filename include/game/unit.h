#ifndef GAME_UNIT_H
#define GAME_UNIT_H
// UNIT_COPIES: the unit game defines it. Then the headers have the inline functions of which retail has a copy behind the ordinary
// functions of that unit; the compiler writes the copies in the order of the definitions. The other units refer to them. While the parts
// are compiled one by one, a few parts have them as ordinary functions.
//
// UNIT_INLINE is for such a function in a header that the part includes as well.
#ifdef WHOLE_UNIT
#define UNIT_INLINE inline
#else
#define UNIT_INLINE
#endif

#endif
