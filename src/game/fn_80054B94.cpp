#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=0x8e,a1+0=0x92700000,0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=0x8e,0x92800000=0x92700000,0x9270003c=1 PPC_RET=fn_80190C20=0 PPC_ARGS=a1=0x92800000
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=0x8e,a1+0=0x92700000,0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=0x8e,0x92800000=0x92700000,0x9270003c=0,0x926002a4=0x40490fdb PPC_RET=fn_80190C20=0 PPC_ARGS=a1=0x92800000
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=0x8e,a1+0=0x92700000,0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=0x8e,0x92800000=0x92700000,0x9270003c=0,0x926002a4=0x47000000 PPC_RET=fn_80190C20=0 PPC_ARGS=a1=0x92800000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x92300014=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5D1C=0,0x803C5D20=0,0x926001fc=3,0x92800000=0x92700000 PPC_ARGS=a1=0x92800000
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x92300014=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Vec3 { F32 x, y, z; };
struct Node { GP(char) obj; char p4[0x10]; GP(Node) next; };
struct List { char p0[0x14]; GP(Node) head; };
struct Mask { S32 value, mask; char pad[0x20]; };
extern "C" {
extern GP(List) lbl_80405778;              // object list
extern Mask lbl_803C5D1C;
extern const F32 lbl_80406F68;              // pi
extern const F32 lbl_80406F6C;              // 2 pi
int fn_80190C20(const char*, const char*);   // strcmp
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
}
static inline Node* Next(Node* n) { return n ? n->next : lbl_80405778->head; }
static inline float Sane(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Find the warp marker named by the record and return the position just in front of it
// and the opposite heading.
extern "C" void fn_80054B94(GP(char)* rec, Vec3* pos, F32* ang) {
    Node* n = lbl_80405778->head;
    if (!n) return;
    do {
        char* o = n->obj;
        List* l = lbl_80405778;
        if (n) n = n->next; else n = l->head;
        if ((F(int, o, 0) & lbl_803C5D1C.mask) == lbl_803C5D1C.value && F(int, o, 0x1fc) == 0x8e &&
            !fn_80190C20(*rec + 0x18, F(char*, F(char*, o, 0x80), 0x94) + 0x20)) {
            *pos = F(Vec3, o, 0x34);
            *ang = F(float, o, 0x2a4);
            if (F(int, *rec, 0x3c) & 1) return;
            float x = pos->x;
            pos->x = fn_8018D424(*ang) * 3.0f + x;
            float z = pos->z;
            pos->z = fn_8018D25C(*ang) * 3.0f + z;
            *ang = WrapPi(Sane(*ang + lbl_80406F68));
            return;
        }
    } while (n);
}
