#ifndef GAME_INLINE_PLACEMENT_NEW_H
#define GAME_INLINE_PLACEMENT_NEW_H

// Without throw(): with it, the compiler tests the address for null first.
inline void* operator new(unsigned, void* at) { return at; }

#endif
