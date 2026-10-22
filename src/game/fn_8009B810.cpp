// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=0,0x92200000=0,0x92000034=0x3f800000,0x92000038=0,0x9200003c=0,0x92100008=0,0x9210000c=0,0x92100010=0,0x92100014=0x40a00000,0x92000608=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=0,0x92200000=0,0x92000034=0x3f800000,0x92000038=0,0x9200003c=0,0x92100008=0,0x9210000c=0,0x92100010=0,0x92100014=0x40a00000,0x92000608=1,0x9200060c=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=0,0x92200000=0,0x92000034=0x3f800000,0x92000038=0,0x9200003c=0,0x92100008=0,0x9210000c=0,0x92100010=0,0x92100014=0x40a00000,0x92000608=1,0x9200060c=0x3c23d70a
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=0,0x92200000=0,0x92000034=0x42c80000,0x92100008=0,0x92100014=0x40a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=1,0x92000090=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=1,0x92000090=5,0x92200000=0x00010000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xb0015,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92000604=1,0x9200008c=0,0x92200000=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xa014e,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=2,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xa014e,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=8,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xc0039,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=21,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xa014e,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=38,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xc0039,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=39,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xa014e,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=40,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xc0039,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x80404F64=0x92400000,0x924003a0=0x92500000,0x92500004=3,0x92300008=0x00400000,0x92000640=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xc0039,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92300008=0x00400000,0x92000640=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xc0039,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92300008=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0xa014e,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x2000c,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92300008=0x04000000,0x92000410=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x2000c,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92300008=0x04000000,0x92000410=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x2000c,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000,0x92300008=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x1234,a3=0x92100000 PPC_POKE=0x92000080=0x92200000,0x920005dc=0x92300000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern GP(char) lbl_80404F64;
void fn_8009A874(char*, int);
float fn_8018CF54(float);                // sqrt
void fn_8020B464(char*, int, char*, char*);     // base message handler
}
// Message handler of a breakable/physics prop (o), after the base handler: a blast (0xb0015) within its radius
// (data: centre +8, radius +0x14) on a live, enabled prop with +0x604 set records the nearest blast delay
// (distance * 0.2) in +0x60c (+0x608 = pending). Messages 0xc0039 / 0xa014e put the prop back at its start
// position (+0x5f0) in levels 2, 8, 0x15, 0x26, 0x27, 0x28 and, for type flag 0x400000, restart a running timer
// +0x640 at 0.001. Message 0x2000c on a prop with type flag 0x4000000 and +0x410 set triggers it (+0x4b0 = 1).
extern "C" void fn_8009B810(char* o, int msg, char* data, char* arg)
{
    fn_8020B464(o, msg, data, arg);
    if (msg == 0xb0015 && F(S32, o, 0x604) != 0) {
        bool dead = false;
        if (F(S32, o, 0x8c) != 0 && F(S32, o, 0x90) <= 0) dead = true;
        if (!dead && !(F(U16, F(GP(char), o, 0x80), 2) & 1)) {
            float dx = F(F32, o, 0x34) - F(F32, data, 8);
            float dy = F(F32, o, 0x38) - F(F32, data, 0xc);
            float dz = F(F32, o, 0x3c) - F(F32, data, 0x10);
            float r = F(F32, data, 0x14);
            float d2 = dx * dx + dy * dy + dz * dz;
            if (!OGe(d2, r * r)) {
                float delay = fn_8018CF54(d2) * 0.2f;
                if (F(S32, o, 0x608) != 0) {
                    if (!OGe(delay, F(F32, o, 0x60c))) F(F32, o, 0x60c) = delay;
                } else {
                    F(F32, o, 0x60c) = delay;
                    F(S32, o, 0x608) = 1;
                }
            }
        }
    }
    if (msg == 0xc0039 || msg == 0xa014e) {
        S32 lvl = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
        if (lvl == 2 || lvl == 8 || lvl == 0x15 || lvl == 0x26 || lvl == 0x27 || lvl == 0x28) {
            U32 x = F(U32, o, 0x5f0), z = F(U32, o, 0x5f8), y = F(U32, o, 0x5f4);
            F(U32, o, 0x34) = x;
            F(U32, o, 0x3c) = z;
            F(U32, o, 0x38) = y;
        }
        char* t = F(GP(char), o, 0x5dc);
        if (t != 0 && (F(U32, t, 8) & 0x400000) && !(OLe(F(F32, o, 0x640), 0.0f) && OGe(F(F32, o, 0x640), 0.0f)))
            F(F32, o, 0x640) = 0.001f;
    }
    if (msg == 0x2000c) {
        if ((F(U32, F(GP(char), o, 0x5dc), 8) & 0x4000000) && F(S32, o, 0x410) != 0) {
            F(S32, o, 0x4b0) = 1;
            fn_8009A874(o, 0);
        }
    }
}
