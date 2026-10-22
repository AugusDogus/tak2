#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS3(a) virtual void Tick(); };
struct M16 { F32 m[16]; };
extern "C" {
extern const F32 lbl_8038A058[];
int fn_8020E6CC(const void* m, void* out);
}
extern "C" void fn_802E1AA0(char* o, F32* m)
{
    char* e = F(char*, o, 0x8c);
    if (!e)
        return;
    F(M16, e, 0x10) = *(M16*)m;
    fn_8020E6CC(F(char*, o, 0x8c) + 0x10, o + 0x4c);
    e = F(char*, o, 0x8c);
    if (F(unsigned char, e, 1) & 0x20) {
        F(Anim*, e, 0x78)->Tick();
    } else {
        float K = lbl_8038A058[0];
        char* t;
        if (!(F(unsigned short, e, 2) & 4))
            t = F(char*, e, 0x78);
        else {
            char* mm = F(char*, e, 0x78);
            if (!(K >= F(float, mm, 8)))
                t = F(char*, mm, 0);
            else if (!(K >= F(float, mm, 0xc)))
                t = F(char*, mm, 4);
            else
                t = F(char*, mm, 8);
        }
        if (t) {
            Vec3f pv = F(Vec3f, t, 4);
            F32* M = (F32*)(e + 0x10);
            Vec3f p(pv.x * M[0] + pv.y * M[4] + pv.z * M[8] + M[12],
                    pv.x * M[1] + pv.y * M[5] + pv.z * M[9] + M[13],
                    pv.x * M[2] + pv.y * M[6] + pv.z * M[10] + M[14]);
            F(Vec3f, e, 0x50) = p;
            float rr = F(float, e, 0x5c);
            Vec3f lo(F(float, e, 0x50) - rr, F(float, e, 0x54) - rr, F(float, e, 0x58) - rr);
            F(Vec3f, e, 0x60) = lo;
            Vec3f hi(F(float, e, 0x50) + rr, F(float, e, 0x54) + rr, F(float, e, 0x58) + rr);
            F(Vec3f, e, 0x6c) = hi;
        }
    }
    for (int i = 0; i < F(int, o, 0x120); i++) {
        char* en = o + 0x16c + i * 0x60;
        if (F(int, en, -0x44) == 1) {
            Vec3f v = F(Vec3f, en, 0);
            Vec3f q(v.x * m[0] + v.y * m[1] + v.z * m[2],
                    v.x * m[4] + v.y * m[5] + v.z * m[6],
                    v.x * m[8] + v.y * m[9] + v.z * m[10]);
            F(Vec3f, en, 0xc) = q;
        }
    }
}
