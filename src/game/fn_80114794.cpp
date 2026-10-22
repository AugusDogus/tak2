#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a2+0=0,0x803C5CFC=0,0x803C5D00=0xffffffff PPC_ARGS=a6=1 PPC_VRET=0 PPC_RET=fn_8021EC98=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0,0x80407070=0x400,0x80405750=0x92100000,0x92100034=0x92200000 PPC_VRET=0 PPC_RET=fn_8021EC98=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0,0x80407070=0x400,0x80405750=0x92100000,0x92100034=0x92200000 PPC_VRET=0 PPC_RET=fn_8021EC98=0
// ppcdiff-run: --sane PPC_ARGS=a6=0 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0,0x80407070=0x400,a3+0=0x92300000,0x92300014=0x92400000 PPC_VRET=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92400000,a6=0 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0,0x80407070=0x400,a3+0=0x92300000,0x92300014=0x92400000 PPC_VRET=0
// ppcdiff-run: --sane PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100 PPC_VRET=0x100
// ppcdiff-run: --sane PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=5,0x803C5E60=0xffffffff PPC_VRET=0
// ppcdiff-run: --sane PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0x200 PPC_VRET=0
// ppcdiff-run: --sane PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0,0x80407070=0x400 PPC_VRET=0x400
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a6=1 PPC_POKE=a2+0=5,0x803C5CFC=5,0x803C5D00=0xffffffff,0x8040706C=0x100,0x803C5E5C=7,0x803C5E60=0xffffffff,0x80405C00=0x200,a2+0x10=0,0x80407070=0x400,0x80405750=0x92100000,0x92100034=0x92200000 PPC_VRET=0 PPC_RET=fn_8021EC98=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
char* fn_8021EC98(void*, void*, void*);    // collision test of an object against a node with the query block
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5CFC[];              // actor type id
extern TypeId lbl_803C5E5C[];              // excluded type id
extern U32 lbl_8040706C;                   // flag: ignores this probe
extern U32 lbl_80407070;                   // flag: blocks without contact
extern U32 lbl_80405C00;                   // node flag: disabled
extern GP(char) lbl_80405750;                 // collision manager; pool at +4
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
    if ((F(U32, node, 0) & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        U32 fl = ((Node*)node)->Flags(a);
        if (fl & lbl_8040706C) return 0;
        if ((F(U32, node, 0) & lbl_803C5E5C[0].mask) == lbl_803C5E5C[0].value) return 0;
        bool off = true;
        if (!(F(U32, node, 0x10) & lbl_80405C00)) off = false;
        if (off) return 0;
        if (!(fl & lbl_80407070)) {
            if (test) {
                char* q = lbl_80405750 + 4;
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
