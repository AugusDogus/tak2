#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Player;
struct Tool { char pad[4]; VS1(a) virtual void GetId(S32*); };
struct Player { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char p70[0x364]; GP(Tool) tool; };
struct Rec { char p0[0x10]; GP(S32) info; };
struct Ring {
    GP(GP(Rec)) data;
    S32 n;
    GP(Rec)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Rec)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Sys { GP(Ring) ring; };
struct Vehicle { GP(Player) pl; };
extern "C" GP(Sys) lbl_804060DC;
extern "C" void fn_801550F8(char*, float);
extern "C" int fn_802FC390(Sys*, int, int, Vec3f*, Vec3f*);
extern "C" void fn_8014C078(Vehicle*);
extern "C" void fn_8014BF64(Vehicle* p)
{
    fn_801550F8((char*)p + 0xf4, 1.0f);
    if (PORT_F(F32, p, 0x108) > 0.0f) return;
    S32 id;
    p->pl->tool->GetId(&id);
    if (id != -1) {
        Vec3f v = p->pl->vel;
        if (lbl_804060DC->ring->At(id)->info[1] <= 9)
            fn_802FC390(lbl_804060DC, 0, id, &p->pl->pos, &v);
    }
    fn_8014C078(p);
}
