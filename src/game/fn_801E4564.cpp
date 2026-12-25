#include "port/types.h"
struct Res { S32 loaded; char pad[0x40]; };
struct Ent { char pad0[0xc]; S32 id; char pad1[0x104 - 0x10]; S32 flags; };
extern "C" void* memset(void* p, int c, unsigned n);
struct PtrArray {
    GP(S32) data; S32 count; S32 size; S32 grow; S32 owned;
    void Clear() { if (owned) { if (data) memset(data, 0, size * 4); } count = 0; }
};
struct O {
    char pad0[0x10]; S32 flags; char pad1[0x80 - 0x14]; GP(Ent) ent; char pad2[0x264 - 0x84]; S32 f264;
    char pad3[0x3f0 - 0x268]; S32 f3f0; char pad4[0x4ec - 0x3f4]; F32 f4ec;
    S32 f4f0, f4f4, f4f8, f4fc, f500, f504, f508, f50c, f510, f514, f518, f51c;
    char pad5[0x52c - 0x520]; S32 f52c; F32 f530; F32 f534; S32 f538;
    char pad6[0x574 - 0x53c]; GP(Res) res; char pad7[0x58c - 0x578]; F32 f58c; F32 f590; S32 f594;
    char pad8[0x5a4 - 0x598]; PtrArray list; char pad9[0x5c8 - 0x5b8]; S32 f5c8;
};
extern "C" {
extern S32 lbl_80405BDC;
extern char gAttrReader[];
int fn_801E2198(O* o);
void fn_801E1DFC(void* g);
void AttribReader_BeginSection(void* g, const char* s);
float Attr_ReadFloat(void* g, const char* a, const char* b);
int fn_801E4CF0(O* o, float f);
void* Heap_New(unsigned n);   // operator new
Res* fn_801E18B4(void* mem, const char* s, int v);
void fn_801E18E4(Res* p, int flags);
}
// Initialises the object state after a successful setup (fn_801E2198); returns 1 on success, 0 otherwise.
extern "C" int fn_801E4564(O* o)
{
    if (!fn_801E2198(o)) return 0;
    o->f3f0 = 2;
    o->f500 = 0;
    o->flags |= lbl_80405BDC;
    o->ent->flags &= ~0x10000000;
    o->f534 = o->f4ec;
    o->f538 = 0;
    o->f51c = 0;
    o->f594 = 0;
    if (o->f264) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "mover_info");
        float r = Attr_ReadFloat(gAttrReader, "mover_step_up", "stepup_height");
        if (r != 3.39e+38f) fn_801E4CF0(o, r);
    } else {
        fn_801E4CF0(o, 0.0f);
    }
    o->res = fn_801E18B4(Heap_New(sizeof(Res)), "riderbone", o->ent->id);
    if (!o->res->loaded) {
        if (o->res) fn_801E18E4(o->res, 3);
        o->res = 0;
    }
    o->f530 = 2.0f;
    o->f52c = -1;
    o->f4f0 = 1;
    o->f590 = 0.5f;
    o->f58c = 0.0f;
    o->list.Clear();
    o->f4fc = 1;
    o->f4f4 = 0;
    o->f4f8 = 0;
    o->f504 = 0;
    o->f50c = 0;
    o->f508 = 0;
    o->f510 = 0;
    o->f5c8 = 0;
    o->f514 = 0;
    return 1;
}
