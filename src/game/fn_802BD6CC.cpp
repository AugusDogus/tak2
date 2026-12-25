#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct Render { char pad[0x24]; S32 locked; S32 mode; Color mat; S32 lights; };
extern "C" {
extern volatile int lbl_80406060;        // light mask
void RenderState__Change(int, int);              // set render state
void GXSetChanMatColor(int, Color);            // GXSetChanMatColor
void GXSetChanCtrl(int, int, int, int, int, int, int);   // GXSetChanCtrl
}
// Material colour and lighting channels (mode: 1 vertex colour, 2 lit); cached.
extern "C" void Gfx__SetMaterialChannel(Render* r, int mode, Color* c)
{
    if (r->locked) return;
    if (mode & 2) RenderState__Change(0x18, 1);
    if (c->r != r->mat.r || c->g != r->mat.g || c->b != r->mat.b || c->a != r->mat.a) {
        r->mat = *c;
        GXSetChanMatColor(4, *c);
    }
    if (mode == r->mode && lbl_80406060 == r->lights) return;
    int lights = lbl_80406060;
    r->mode = mode;
    r->lights = lights;
    if (mode & 2) {
        if (mode & 1) {
            GXSetChanCtrl(0, 1, 1, 0, lights, 2, 1);
            GXSetChanCtrl(2, 0, 0, 1, 0, 2, 1);
        } else {
            GXSetChanCtrl(0, 1, 0, 0, lights, 2, 1);
            GXSetChanCtrl(2, 0, 0, 0, 0, 2, 1);
        }
    } else if (mode & 1) {
        GXSetChanCtrl(4, 0, 0, 1, 0, 2, 1);
    } else {
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 1);
    }
}
