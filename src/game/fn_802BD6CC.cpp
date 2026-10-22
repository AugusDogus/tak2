#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct Render { char pad[0x24]; S32 locked; S32 mode; Color mat; S32 lights; };
extern "C" {
extern volatile int lbl_80406060;        // light mask
void fn_802B1920(int, int);              // set render state
void fn_803219A4(int, Color);            // GXSetChanMatColor
void fn_80321AD0(int, int, int, int, int, int, int);   // GXSetChanCtrl
}
// Material colour and lighting channels (mode: 1 vertex colour, 2 lit); cached.
extern "C" void fn_802BD6CC(Render* r, int mode, Color* c)
{
    if (r->locked) return;
    if (mode & 2) fn_802B1920(0x18, 1);
    if (c->r != r->mat.r || c->g != r->mat.g || c->b != r->mat.b || c->a != r->mat.a) {
        r->mat = *c;
        fn_803219A4(4, *c);
    }
    if (mode == r->mode && lbl_80406060 == r->lights) return;
    int lights = lbl_80406060;
    r->mode = mode;
    r->lights = lights;
    if (mode & 2) {
        if (mode & 1) {
            fn_80321AD0(0, 1, 1, 0, lights, 2, 1);
            fn_80321AD0(2, 0, 0, 1, 0, 2, 1);
        } else {
            fn_80321AD0(0, 1, 0, 0, lights, 2, 1);
            fn_80321AD0(2, 0, 0, 0, 0, 2, 1);
        }
    } else if (mode & 1) {
        fn_80321AD0(4, 0, 0, 1, 0, 2, 1);
    } else {
        fn_80321AD0(4, 0, 0, 0, 0, 2, 1);
    }
}
