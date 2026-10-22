#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS3(a) virtual void Tick(); };
extern "C" {
extern const F32 lbl_8038A2F4[];
void fn_802F0490(void*, void*, U16*, float, float);  // out a3=1
void fn_802F4530(void*, int);
void fn_802EEE64(void*, void*, unsigned short);
}
extern "C" void fn_802F0238(char* o, char* s)
{
    for (int i = 0; i < F(int, s, 0x24); i++) {
        int off = i * 0x1c0;
        unsigned short out;
        fn_802F0490(s, F(char*, s, 0x20) + off + 0x10, &out, F(float, s, 0x10), F(float, F(char*, F(char*, s, 0x20) + off, 0x1b4), 8));
        fn_802F4530(F(char*, s, 0x20) + off + 0x100, 1);
        fn_802EEE64(o, F(char*, s, 0x20) + off, out);
        char* e = F(char*, s, 0x20) + off;
        if (F(unsigned char, e, 1) & 0x20) {
            F(Anim*, e, 0x78)->Tick();
        } else {
            float K = lbl_8038A2F4[0];
            char* t;
            if (!(F(unsigned short, e, 2) & 4))
                t = F(char*, e, 0x78);
            else {
                char* m = F(char*, e, 0x78);
                if (!(K >= F(float, m, 8)))
                    t = F(char*, m, 0);
                else if (!(K >= F(float, m, 0xc)))
                    t = F(char*, m, 4);
                else
                    t = F(char*, m, 8);
            }
            if (t) {
                Vec3f v = F(Vec3f, t, 4);
                F32* M = (F32*)(e + 0x10);
                Vec3f p(v.x * M[0] + v.y * M[4] + v.z * M[8] + M[12],
                        v.x * M[1] + v.y * M[5] + v.z * M[9] + M[13],
                        v.x * M[2] + v.y * M[6] + v.z * M[10] + M[14]);
                F(Vec3f, e, 0x50) = p;
                float r = F(float, e, 0x5c);
                Vec3f lo(F(float, e, 0x50) - r, F(float, e, 0x54) - r, F(float, e, 0x58) - r);
                F(Vec3f, e, 0x60) = lo;
                Vec3f hi(F(float, e, 0x50) + r, F(float, e, 0x54) + r, F(float, e, 0x58) + r);
                F(Vec3f, e, 0x6c) = hi;
            }
        }
    }
}
