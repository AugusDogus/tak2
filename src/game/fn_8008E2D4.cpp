#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80355968[];
#define VEC_ONE lbl_80355968[0]
#include "math/vec.h"
extern "C" {
extern F32 lbl_8035596C[];
extern F32 lbl_80355970[];
extern F32 lbl_80355974[];
extern F32 lbl_80355978[];
extern F32 lbl_8035597C[];
extern F32 lbl_80355980[];
extern F32 lbl_80355984[];
extern char lbl_8034BB90[];
extern char lbl_803A0280[];
extern char lbl_803D5340[];
extern char* const lbl_8040572C;
extern char* const lbl_80405778;
void fn_802760C4(char*, void*);  // out a2=2 (resource handle pair)
char* fn_801BB8D8(int);
char* fn_800A08A0(char*, void*, Vec3f*, Mtx33*, Vec3f*, Vec3f*, int, int, float, float);  // in a2=2
void fn_80253E94(char*, char*);
void fn_800A09C4(char*, char*);
void fn_8028D774(char*, Vec3f*, Vec3f*, int, int, int, float, float, float, float, int, int, int, int);
int fn_80190D44(char*, char*);
int fn_80190C20(char*, char*);
void fn_801C0BD0(char*, char*, int, float, float);
void fn_801C0A78(char*, Vec3f*, int, int);
void fn_8008F3E8(char*);
void fn_800922E4(char*, float);
void fn_801CA8D4(char*, int, void*, char*, int);
void fn_80215348(float, float, float, float, float, char*, Vec3f*);  // in a2=3
void fn_8020B34C(char*);
void fn_801CA6EC(char*, int, char*, char*, char*);
}
struct Rec {
    S32 type, id;
    Vec3f pos, w;
    S32 flag;
    Rec() { type = 0; id = -1; }
};
struct Ent { char name[0x32]; char name2[0x32]; F32 f; };
#define V(o) F(Vec3f, p, o)

// Launch the queued debris pieces of an object (rotate each into the object's frame, spawn its
// effect object at position + offset), then the impact effect, name-table lookup and sounds.
extern "C" void fn_8008E2D4(char* p, Vec3f* q) {
    char* n;
    for (n = F(char*, p, 0x7ac); n; n = F(char*, n, 0x14)) {
        Vec3f* v = &F(Vec3f, n, 8);
        *v = *v * F(Mtx33, p, 0x40);
        Vec3f d = *v;
        d.Normalize();
        Vec3f vel = d * lbl_8035596C[0];
        d *= lbl_8035596C[0];
        d.y = d.y + VEC_ONE;
        d = d + *q;
        char dummy[8];   // handle of the piece resource, filled by fn_802760C4
        fn_802760C4(F(char*, n, 0), dummy);
        char* mem = fn_801BB8D8(0x37c);
        Vec3f pos = V(0x34) + *v;
        char* o = fn_800A08A0(mem, dummy, &pos, &F(Mtx33, p, 0x40), &d, &vel, F(int, p, 0x760),
                              F(int, p, 0x764), F(float, p, 0x794), lbl_80355970[0]);
        F(char*, n, 4) = o;
        fn_80253E94(lbl_80405778, o);
        if (F(unsigned char, p, 0x630)) fn_800A09C4(F(char*, n, 4), p + 0x630);
    }
    if (F(unsigned char, p, 0x5fe)) {
        Vec3f up;
        float k = lbl_80355974[0];
        up.x = k; up.y = k; up.z = k;
        up.y = VEC_ONE;
        Vec3f pos = V(0x34);
        pos.y = pos.y + VEC_ONE;
        fn_8028D774(p + 0x5fe, &pos, &up, 0, 0, 0, k, VEC_ONE, VEC_ONE, VEC_ONE, 0, -1, 0, 0);
    }
    char* name = p + 0x662;
    char* tail = p + 0x194;
    if (fn_80190D44(name, lbl_8034BB90) == 0) {
        for (unsigned i = 0; i <= 6; i++) {
            Ent* e = &((Ent*)lbl_803A0280)[i];
            if (fn_80190C20(e->name, p + 0x5cc) == 0) {
                fn_801C0BD0(e->name2, p, 0, e->f, lbl_80355974[0]);
                break;
            }
        }
    } else {
        fn_801C0A78(name, &V(0x34), 0, 0);
    }
    if (F(int, p, 0x754)) fn_8008F3E8(p);
    fn_800922E4(p, lbl_80355974[0]);
    F(int, p, 0x7b0) = 0;
    F(int, p, 0x75c) = 0;
    if (F(int, p, 0x704)) {
        Rec r;
        r.pos = V(0x34);
        float a = F(float, p, 0x788);
        float h = lbl_80355970[0];
        r.type = 4;
        r.w = Vec3f(a * h, a, F(float, p, 0x78c));
        r.flag = 1;
        fn_801CA8D4(lbl_803D5340, 0xb0015, &r, p, 1);
        Vec3f e = V(0x34);
        fn_80215348(h, lbl_80355978[0], lbl_8035597C[0], lbl_80355980[0], lbl_80355984[0], lbl_8040572C, &e);
    }
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, tail);
}
