#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Obj;
extern "C" void fn_8020A470(Obj* o);
struct Base {
    char pad[0x30];
    VS8(a) VS8(b) VS4(c) virtual void Upd();   // slot 20
    VS8(d) VS8(e) VS8(f) VS8(g) VS4(h) VS2(i) virtual void SetPos(const Vec3f* p); virtual void SetRot(const Mtx33* m);   // slots 59, 60
};
struct Obj : Base {
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    Vec3f f70;
    char pad7c[0x270 - 0x7c];
    S32 world;
    char pad274[0x27c - 0x274];
    Vec3f worldPos;
    Vec3f local;
    char pad294[0x57c - 0x294];
    GP(Obj) att;
    void UpdateWorld() { if (!world) worldPos = local * rot + pos; }
};
// Pushes the position/rotation to the attached object (+0x57c), refreshes the world position, copies its two vectors and updates.
extern "C" void fn_801E5D58(Obj* o)
{
    if (o->att) {
        o->att->SetPos(&o->pos);
        o->att->SetRot(&o->rot);
        o->UpdateWorld();
        o->vel = o->att->vel;
        o->f70 = o->att->f70;
        o->Upd();
    }
    fn_8020A470(o);
}
