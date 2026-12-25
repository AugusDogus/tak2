#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
struct Clock { F32 dt; F32 now; F32 rate; };
struct Model { char pad[0x60]; Vec3f lo, hi; };
struct Base { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void Upd(); };
struct Obj : Base {
    Vec3f pos; Mtx33 rot; char pad1[0x80 - 0x64]; GP(Model) model; char pad2[0x114 - 0x84]; F32 fade; const Mtx33& Rot() const { return rot; } const Vec3f& Pos() const { return pos; } 
};
extern "C" {
extern Clock lbl_803D5278;
extern S32 lbl_80405770;
extern char lbl_803D5F38[];
void fn_8023AF58(Obj*, float);
void fn_801BDA74(const Vec3f&, const Vec3f&, int);
void fn_801BDE90(Vec3f*, Vec3f*, void*, int);
}
// Updates the model, counts the fade timer down, and draws the axes and the bounding box when the debug flag is set.
extern "C" void fn_8023BFA4(Obj* o)
{
    o->Upd();
    if (o->fade > 0.0f) {
        o->fade -= lbl_803D5278.dt;
        if (!(o->fade > 0.0f)) {
            o->fade = 0.0f;
            fn_8023AF58(o, 0.0f);
        }
    }
    if (lbl_80405770) {
        Vec3f x(1.0f, 0.0f, 0.0f);
        Vec3f y(0.0f, 1.0f, 0.0f);
        Vec3f z(0.0f, 0.0f, 1.0f);
        fn_801BDA74(o->pos, x * o->Rot() + o->pos, 0);
        fn_801BDA74(o->pos, y * o->Rot() + o->pos, 1);
        fn_801BDA74(o->pos, z * o->Rot() + o->pos, 2);
        fn_801BDE90(&o->model->lo, &o->model->hi, lbl_803D5F38, 6);
    }
}
