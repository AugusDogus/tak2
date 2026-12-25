#include "port/types.h"
struct PadState { U16 button; S8 x, y, cx, cy; U8 l, r, a, b; S8 err; char pad; };
struct System { char p0[0x18]; PadState pads[4]; char p48[0x14]; U32 resetMask; };
// Pad of the input system: 19 buttons {held last frame, held now}, 17 axes, a response curve per axis.
struct Pad {
    struct Key { S32 was, now; } keys[19];
    F32 axes[17];            // +0x98
    S32 xdc, xe0, xe4;
    GP(char) vt;
    F32 curve[17][256];      // +0xec
    S32 port;                // +0x44ec
    GP(System) sys;
    void Set(int i, int v) { keys[i].now = v; }
    void SetAxis(int i, int v) { axes[i] = curve[i][v + 128]; }
};
extern "C" {
void fn_801AB1F4(Pad*);      // last frame = now
void Controller__DeriveStickDirections(Pad*);      // stick to d-pad
}
extern "C" void fn_801AE470(Pad* o)
{
    fn_801AB1F4(o);
    PadState* e = &o->sys->pads[o->port];
    if (e->err != 0) {
        if (e->err == -1) o->sys->resetMask |= 0x80000000u >> o->port;
        e->x = 0;
        e->y = 0;
        e->cx = 0;
        e->cy = 0;
        e->button = 0;
        e->l = 0;
        e->r = 0;
        e->a = 0;
        e->b = 0;
    }
    o->SetAxis(1, e->x);
    o->SetAxis(2, e->y);
    o->SetAxis(3, e->cx);
    o->SetAxis(4, e->cy);
    o->Set(1, e->button & 1);
    o->Set(3, (e->button >> 1) & 1);
    o->Set(4, (e->button >> 3) & 1);
    o->Set(2, (e->button >> 2) & 1);
    o->Set(13, (e->button >> 12) & 1);
    o->Set(14, 0);
    o->Set(6, (e->button >> 8) & 1);
    o->Set(5, (e->button >> 9) & 1);
    o->Set(7, (e->button >> 10) & 1);
    o->Set(8, (e->button >> 11) & 1);
    o->Set(18, (e->button >> 4) & 1);
    o->Set(10, (e->button >> 5) & 1);
    o->Set(12, 0);
    o->Set(16, 0);
    o->Set(9, (e->button >> 6) & 1);
    o->Set(11, 0);
    o->Set(15, 0);
    o->Set(17, 0);
    Controller__DeriveStickDirections(o);
}
