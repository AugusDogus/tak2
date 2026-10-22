#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" void fn_8020A470(void* o);
struct Cp { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h) virtual void SetPos(Vec3f* p); virtual void SetRot(Mtx33* m); };   // slots 59, 60
struct Ow { char d[0x30]; VS8(a) VS8(b) VS4(c) virtual void Upd(); };   // slot 20
// Pushes the position/rotation to the attached object (+0x57c), refreshes the world position, copies its two vectors and updates.
extern "C" void fn_801E5D58(char* o)
{
    Cp* c = PORT_F(Cp*, o, 0x57c);
    if (c) {
        Vec3f* p = (Vec3f*)(o + 0x34);
        Mtx33* m = (Mtx33*)(o + 0x40);
        c->SetPos(p);
        PORT_F(Cp*, o, 0x57c)->SetRot(m);
        if (!PORT_F(S32, o, 0x270))
            PORT_F(Vec3f, o, 0x27c) = PORT_F(Vec3f, o, 0x288) * *m + *p;
        PORT_F(Vec3f, o, 0x64) = PORT_F(Vec3f, PORT_F(char*, o, 0x57c), 0x64);
        PORT_F(Vec3f, o, 0x70) = PORT_F(Vec3f, PORT_F(char*, o, 0x57c), 0x70);
        ((Ow*)o)->Upd();
    }
    fn_8020A470(o);
}
