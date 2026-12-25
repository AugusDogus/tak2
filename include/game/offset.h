#ifndef GAME_OFFSET_H
#define GAME_OFFSET_H
// A member whose class does not declare it yet: the T at byte offset `off` of the object at p.
#define OFF(T, p, off) (*(T*)((char*)(p) + (off)))
#endif
