#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct CamCtl {
    char pad[0xc];
    VS4(a)
    virtual int Mode();                  // slot 4
};
extern "C" {
extern GP(char) lbl_80404EDC;            // HUD / session
extern F32 lbl_803D6148[];               // camera up vector
extern char lbl_8035F800[];              // attach bone name
extern char lbl_803633AC[];              // effect name
extern char lbl_803633BC[];              // sound name
void fn_8010F194(void*, void*);
void fn_8005559C(char*, int, int, float);
void fn_801187FC(char*, int, int, int, int, int);   // start player animation
void fn_8009B680(void*);
void fn_8011BDD8(char*, int);
void fn_80115880(void*, float);
void fn_8023B958(void*, const char*, char*);         // out a3=1
Vec3f fn_8023BF5C(void*, int);
void fn_8023C384(char*, int);
void fn_8028D774(const char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
void fn_801C09A4(char*, int, float, float);
int fn_80214620(void*, int);
char* fn_8021467C(void*, int);
void fn_80217548(void*, Vec3f*);         // in a2=3
void fn_802174F8(void*, Vec3f*);         // in a2=3
void fn_80217568(void*, F32*);
void fn_8003B8E8(char*);
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Anim(char* s, int id) { fn_801187FC(F(GP(char), s, 0), id, 1, 1, 0, 1); }
static inline void AnimKeep(char* s, int id)
{
    Anim(s, id);
    F(U16, s, 0xe8) = (U16)id;
}
// stand at the mount: take its heading and stop
static inline void Settle(char* s)
{
    F(F32, F(GP(char), s, 0), 0x36c) = F(F32, F(GP(char), F(GP(char), s, 0x11c), 0x27c), 0x2a4);
    char* own = F(GP(char), s, 0);
    F(F32, own, 0x64) = 0.0f;
    F(F32, own, 0x6c) = 0.0f;
    F(F32, own, 0x68) = 0.0f;
    own = F(GP(char), s, 0);
    F(F32, own, 0x70) = 0.0f;
    F(F32, own, 0x78) = 0.0f;
    F(F32, own, 0x74) = 0.0f;
}
// Scripted player state: enter. Records the camera mode and heading, clears the HUD prompt and starts the animation
// (and side effects) of the sub-state s+0xf4.
extern "C" void fn_80146D88(char* s)
{
    fn_8010F194(F(GP(char), s, 0), s + 0x120);
    char* cam = F(GP(char), F(GP(char), F(GP(char), s, 0), 0x5bc4), 0x80);
    S32 mode = cam ? ((CamCtl*)cam)->Mode() : 0;
    F(S32, s, 0xec) = mode;
    F(S32, s, 0xfc) = 0;
    F(U16, s, 0xe8) = 0;
    F(F32, s, 0xf0) = F(F32, F(GP(char), s, 0), 0x36c);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    switch (F(S32, s, 0xf4)) {
    case 1:
    case 2: {
        AnimKeep(s, F(S32, s, 0xf4) == 1 ? 0xd00 : 0xd01);
        char* own = F(GP(char), s, 0);
        F(S32, own, 0x64d8) = F(S32, own, 0x64d4);
        break;
    }
    case 0xc:
        AnimKeep(s, 0x2800);
        break;
    case 9: {
        AnimKeep(s, 0x1a00);
        char* own = F(GP(char), s, 0);
        F(S32, own, 0x64d8) = F(S32, own, 0x64d4);
        fn_8009B680(F(GP(char), F(GP(char), s, 0), 0x64d8));
        break;
    }
    case 4:
        fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
        AnimKeep(s, 0xe00);
        break;
    case 5:
        AnimKeep(s, 0xf00);
        break;
    case 0xb:
        AnimKeep(s, 0x2400);
        break;
    case 6:
        AnimKeep(s, 0x500);
        break;
    case 7: {
        char* own = F(GP(char), s, 0);
        F(F32, own, 0x64e8) = 43.900001525878906f;
        F(F32, own, 0x64ec) = 91.5999984741211f;
        own = F(GP(char), s, 0);
        F(F32, own, 0x64f0) = 53.400001525878906f;
        F(F32, own, 0x64f4) = 11.399999618530273f;
        F(F32, own, 0x64f8) = -122.19999694824219f;
        Anim(s, 0x1000);
        break;
    }
    case 8:
        AnimKeep(s, 0x1600);
        fn_8011BDD8(F(GP(char), F(GP(char), s, 0), 0x5bf8), 0);
        break;
    case 0xa:
        Anim(s, 0x2000);
        F(U16, s, 0xe8) = 0;
        break;
    case 0xd:
        Anim(s, 0x3400);
        F(U16, s, 0xe8) = 0;
        break;
    case 0xf:
        AnimKeep(s, 0x6000);
        break;
    case 0x10: {
        AnimKeep(s, 0x6100);
        char* t = F(GP(char), F(GP(char), s, 0x11c), 0x27c);
        char* own = F(GP(char), s, 0);
        U32 x = F(U32, t, 0x34), y = F(U32, t, 0x38), z = F(U32, t, 0x3c);
        F(U32, own, 0x34) = x;
        F(U32, own, 0x3c) = z;
        F(U32, own, 0x38) = y;
        Settle(s);
        break;
    }
    case 0x11: {
        Anim(s, 0x200);
        char* own = F(GP(char), s, 0);
        F(U16, s, 0xe8) = 0;
        fn_80115880(own, 0.05f - F(F32, own, 0x21c));
        fn_8023B958(F(GP(char), F(GP(char), s, 0x11c), 0x27c), lbl_8035F800, s + 0x118);
        own = F(GP(char), s, 0);
        Vec3f p = fn_8023BF5C(F(GP(char), F(GP(char), s, 0x11c), 0x27c), F(U8, s, 0x118));
        F(F32, own, 0x34) = p.x;
        F(F32, own, 0x3c) = p.z;
        F(F32, own, 0x38) = p.y;
        Settle(s);
        break;
    }
    case 0x12: {
        Anim(s, 0x7800);
        fn_8023C384(F(GP(char), s, 0), 0);
        char* m = F(GP(char), F(GP(char), s, 0), 0x80);
        F(U32, m, 0x104) = F(U32, m, 0x104) & ~0x2000u;
        F(S32, s, 0x208) = 0;
        fn_8028D774(lbl_803633AC, F(GP(char), s, 0) + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        fn_801C09A4(lbl_803633BC, 0, 1.0f, 0.0f);
        char* own = F(GP(char), s, 0);
        char* pc = F(GP(char), own, 0x5bc4);
        PORT_TEMP(Vec3f, eye)(F(F32, pc, 0x40), F(F32, pc, 0x44), F(F32, pc, 0x48));
        pc = F(GP(char), own, 0x5bc4);
        PORT_TEMP(Vec3f, look)(-F(F32, pc, 0x64), -F(F32, pc, 0x68), -F(F32, pc, 0x6c));
        pc = F(GP(char), own, 0x5bc4);
        if (fn_80214620(pc + 0x70, 4) != 0) {
            F(F32, pc, 0x8c) = 0.0f;
            if (F(S32, pc, 0x84) != 0) {
                F(F32, pc, 0x8c) = F(F32, pc, 0x88);
                U32 x = F(U32, pc, 0x40), z = F(U32, pc, 0x48), y = F(U32, pc, 0x44);
                F(U32, pc, 0x94) = x;
                F(U32, pc, 0x9c) = z;
                F(U32, pc, 0x98) = y;
                for (int i = 0; i < 9; i++)
                    F(F32, pc, 0xa0 + i * 4) = F(F32, pc, 0x4c + i * 4);
            }
        }
        char* co = fn_8021467C(F(GP(char), F(GP(char), s, 0), 0x5bc4) + 0x70, 4);
        fn_80217548(co, &eye);
        fn_802174F8(co, &look);
        fn_80217568(co, lbl_803D6148);
        break;
    }
    case 0x13:
        AnimKeep(s, 0x7400);
        break;
    case 0x14:
        AnimKeep(s, 0x7500);
        break;
    case 0x15: {
        S32 k = F(S32, F(GP(char), s, 0x11c), 0x280);
        if (k == 0) {
            Anim(s, 0x7700);
            break;
        }
        Anim(s, k == 1 ? 0x7701 : 0x7702);
        char* own = F(GP(char), s, 0);
        F(F32, s, 0x210) = 1.0f;
        U32 x = F(U32, own, 0x34), z = F(U32, own, 0x3c), y = F(U32, own, 0x38);
        F(U32, s, 0x218) = x;
        F(U32, s, 0x21c) = y;
        F(U32, s, 0x220) = z;
        char* t = F(GP(char), s, 0x11c);
        own = F(GP(char), s, 0);
        float dz = F(F32, t, 0x254) - F(F32, own, 0x3c);
        float dx = F(F32, t, 0x24c) - F(F32, own, 0x34);
        F(F32, s, 0x214) = dx * dx + Mulf(dz, dz);
        break;
    }
    case 0x16:
        Anim(s, 0x7900);
        fn_8003B8E8(F(GP(char), lbl_80404EDC, 0x54a0));
        break;
    default:
        break;
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=0,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=1,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=2,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=3,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=4,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=5,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=6,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=7,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=8,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=9,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=10,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=11,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=12,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=13,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=14,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=15,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=16,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=17,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=18,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=19,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=20,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=21,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=22,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=0,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=23,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=0,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=18,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=2,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=18,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=21,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0,a1+0xf4=21,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80214620=0 PPC_POKE=a1+0=0x92600000,0x92605bc4=0x92610000,0x92610080=0x92620000,a1+0xf4=21,a1+0x11c=0x92630000,0x9263027c=0x92640000,0x92630280=1,0x92600080=0x92650000,0x92610084=1,0x80404EDC=0x92660000
