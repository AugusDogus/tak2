#ifndef GAME_M9_H
#define GAME_M9_H
#include "port/types.h"
// 3x3 float matrix copied member by member (struct assignment would emit a word-copy loop).
struct M9 { F32 a, b, c, d, e, f, g, h, i; };
static inline void Cp(M9* d, M9* s) {
    d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e; d->f = s->f; d->g = s->g; d->h = s->h; d->i = s->i;
}
#endif
