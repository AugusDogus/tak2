#include "port/types.h"
struct Clock { S32 f0, f4, f8, fc; U32 frameMs; S32 f14, f18; F32 f1c, f20, f24, f28, f2c, f30; S32 f34, f38, mode; };
// Game clock reset: 17 ms frames (mode 3).
extern "C" void fn_801C146C(Clock* c)
{
    unsigned ms = 17;
    c->f0 = 0;
    c->f8 = 0;
    c->frameMs = ms;
    c->f14 = 0;
    c->f18 = 0;
    c->f1c = (float)c->frameMs * 0.001f;
    c->f20 = 0.0f;
    c->f24 = 0.0f;
    c->f28 = c->f1c;
    c->f2c = 0.0f;
    c->f30 = 0.0f;
    c->mode = 3;
}
