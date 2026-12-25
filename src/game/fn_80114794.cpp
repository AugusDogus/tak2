#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
char* fn_8021EC98(void*, void*, void*);    // collision test of an object against a node with the query block
struct TypeId { U32 value, mask; };
extern TypeId kClass_Protagonist[];              // actor type id
extern TypeId kClass_Pickup[];              // excluded type id
extern U32 lbl_8040706C;                   // flag: ignores this probe
extern U32 lbl_80407070;                   // flag: blocks without contact
extern U32 lbl_80405C00;                   // node flag: disabled
extern GP(char) gCollision;                 // collision manager; pool at +4
extern const F32 lbl_8035FA74[];         // -1
extern const F32 lbl_8035FA78[];         // 0
}
struct Node { char pad[0x30]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual U32 Flags(char* a); };
// Probe filter for a thrown object (a) against a world node: non-actors pass (1, distance -1); an actor that
// ignores the probe, is of the excluded type or disabled is skipped (0); a blocking actor passes; otherwise in
// test mode the collision query runs (result in *out, 1 when it hit), and in confirm mode the stored contact (*out)
// must belong to a (distance 0).
extern "C" int fn_80114794(char* a, char* node, GP(char)* out, int test, F32* dist)
{
    *dist = lbl_8035FA74[0];
    if ((F(U32, node, 0) & kClass_Protagonist[0].mask) == kClass_Protagonist[0].value) {
        U32 fl = ((Node*)node)->Flags(a);
        if (fl & lbl_8040706C) return 0;
        if ((F(U32, node, 0) & kClass_Pickup[0].mask) == kClass_Pickup[0].value) return 0;
        bool off = true;
        if (!(F(U32, node, 0x10) & lbl_80405C00)) off = false;
        if (off) return 0;
        if (!(fl & lbl_80407070)) {
            if (test) {
                char* q = gCollision + 4;
                char* src = F(GP(char), q, 0x30);
        F(S32, q, 0xc) = F(S32, src, 0xc);
        F(S32, q, 0x10) = F(S32, src, 0x10);
        F(S32, q, 0x14) = F(S32, q, 8);
                *out = fn_8021EC98(a, node, q);
                if (*out == 0) return 0;
            } else if (a == F(GP(char), *out, 0x14)) {
                *dist = lbl_8035FA78[0];
            }
        }
    }
    return 1;
}
