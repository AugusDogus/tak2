#include "port/types.h"
struct Q { S32 a, b, c, d; };
extern "C" Q* fn_802F5748(Q* q) { q->b = 0; q->a = 0; q->c = 0; q->d = 0; return q; }
