#include "port/types.h"
#define VEC_ONE lbl_80346A1C[0]
extern "C" float lbl_80346A1C[];
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

extern F32 lbl_80346A18[], lbl_80346A20[];
extern F32 lbl_80406F88;   // pi / 180
extern F32 lbl_803D5278[];
float fn_8018D25C(float);    // cosf
void fn_800F03A0(void*, int, float);
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((Globals*)lbl_80404F64)->Get(i);
}
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual Vec3f Point(float t);     // +0x10
    virtual Vec3f Tangent(float t);   // +0x18
    virtual float At(Vec3f p);        // +0x20
};

// Script (meters, player, track): flag the meters when the player moves against the track
// direction (more than 150 degrees off) while not airborne.
extern "C" void fn_8001EF70(char* a, void* b) {
    void* m = PORT_PTR(void, fn_802AB650(a, b));
    int i = fn_802AB650(a, b);
    Track* t = PORT_PTR(Track, fn_802AB650(a, b));
    char* p = Player(i);
    float at = t->At(F(Vec3f, p, 0x34));
    Vec3f pt = t->Point(at);
    Vec3f dir = t->Tangent(at);
    Vec3f* pd = &dir;
    Vec3f v = F(Vec3f, p, 0x64);
    Vec3f* pv = &v;
    pv->y = lbl_80346A18[0];
    pd->y = lbl_80346A18[0];
    dir.Normalize();
    v.Normalize();
    float dot = (dir * v).Ref().Sum();
    int back = 0;
    if (dot < -fn_8018D25C(lbl_80406F88 * lbl_80346A20[0]))
        back = F(float, p, 0x6370) <= lbl_80346A18[0];
    fn_800F03A0(m, back, lbl_803D5278[0]);
}
