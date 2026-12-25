#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Vec3 { F32 x, y, z; };
struct Node { GP(char) obj; char p4[0x10]; GP(Node) next; };
struct List { char p0[0x14]; GP(Node) head; };
struct Mask { S32 value, mask; char pad[0x20]; };
extern "C" {
extern GP(List) gActorMgr;              // object list
extern Mask kClass_Simple;
extern const F32 lbl_80406F68;              // pi
extern const F32 lbl_80406F6C;              // 2 pi
int strcasecmp(const char*, const char*);   // strcmp
float sinf(float);               // sinf
float cosf(float);               // cosf
}
static inline Node* Next(Node* n) { return n ? n->next : gActorMgr->head; }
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
    Node* n = gActorMgr->head;
    if (!n) return;
    do {
        char* o = n->obj;
        List* l = gActorMgr;
        if (n) n = n->next; else n = l->head;
        if ((F(int, o, 0) & kClass_Simple.mask) == kClass_Simple.value && F(int, o, 0x1fc) == 0x8e &&
            !strcasecmp(*rec + 0x18, F(char*, F(char*, o, 0x80), 0x94) + 0x20)) {
            *pos = F(Vec3, o, 0x34);
            *ang = F(float, o, 0x2a4);
            if (F(int, *rec, 0x3c) & 1) return;
            float x = pos->x;
            pos->x = sinf(*ang) * 3.0f + x;
            float z = pos->z;
            pos->z = cosf(*ang) * 3.0f + z;
            *ang = WrapPi(Sane(*ang + lbl_80406F68));
            return;
        }
    } while (n);
}
