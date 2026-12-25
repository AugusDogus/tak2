#include "port/types.h"
#include "math/vec.h"
struct Effect;
struct Wheel {
    char p0[0xc8];
    S32 surface;                    // +0xc8 surface id under the wheel
    char pcc[0xe4 - 0xcc];
    Vec3f normal;                   // +0xe4 contact normal
    char pf0[0x230 - 0xf0];
    GP(Effect) dust;                // +0x230
    char p234[0x8a8 - 0x234];
    int Surface() const { return surface; }
    Effect* Dust() const { return dust; }
    const Vec3f& Normal() const { return normal; }
};
struct WheelSlot { GP(char) inst; Wheel w; };           // 0x8ac bytes
struct Axle { F32 width; F32 f4; WheelSlot side[2]; };  // 0x1160 bytes
struct Cart {
    char p0[0x584];
    F32 clock;                      // +0x584
    char p588[0x5c0 - 0x588];
    Axle axle[2];                   // +0x5c0
};
extern "C" {
void fn_800E53BC(Cart*);            // clear the contact summary
void fn_800E53F0(Cart*, int v);     // add a surface id to the summary
void fn_800E5484(Cart*);
void fn_800E62BC(Cart*);
int fn_800EA674(Wheel*);            // wheel on the ground?
void fn_800ED734(Wheel*, float dt); // wheel step
int fn_801AFC98(Cart*);
int Emitter__Activate(Effect*);          // effect on
int Emitter__Deactivate(Effect*);          // effect off
}
// Per-frame step of a four-wheeled cart over dt: base step, contact summary cleared, then each wheel is stepped; a
// grounded wheel adds its surface id to the summary and switches its dust effect on, an airborne one switches it off.
// Then the two follow-up steps run and the cart's clock advances. The summed contact normals are not used.
extern "C" void fn_800E5578(Cart* s, float dt)
{
    fn_801AFC98(s);
    fn_800E53BC(s);
    Vec3f sum(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            fn_800ED734(&s->axle[i].side[j].w, dt);
            if (fn_800EA674(&s->axle[i].side[j].w)) {
                fn_800E53F0(s, s->axle[i].side[j].w.Surface());
                sum += s->axle[i].side[j].w.Normal();
                if (s->axle[i].side[j].w.Dust()) Emitter__Activate(s->axle[i].side[j].w.Dust());
            } else {
                if (s->axle[i].side[j].w.Dust()) Emitter__Deactivate(s->axle[i].side[j].w.Dust());
            }
        }
    }
    fn_800E5484(s);
    fn_800E62BC(s);
    s->clock += dt;
}
