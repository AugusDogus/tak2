// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x49
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5b
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5c
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5d
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5e
#include "port/types.h"
#include "math/vec.h"
// Colour whose assignment goes through Set and returns a copy, as in the original.
struct Colour {
    F32 r, g, b, a;
    Colour() {}
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    Colour operator=(const Colour& o) { Set(o.r, o.g, o.b, o.a); return *this; }
};
// Dynamic light (0xbc bytes): colour, position, range; linked into the light list.
struct Light {
    Colour col;
    Vec3f pos;                           // +0x10
    char pad1c[0x4c - 0x1c];
    S32 m4c;
    F32 m50, m54, range;
    char pad5c[0x70 - 0x5c];
    U32 flags;                           // +0x70
    char pad74[0xbc - 0x74];
    void SetPos(const Vec3f& p) { pos = p; }
};
struct Owner { char pad0[0x34]; Vec3f pos; };
struct Pickup {
    GP(Owner) owner;
    char pad4[0x18c - 4];
    S32 kind;                            // +0x18c
    char pad190[8];
    GP(Light) light;                     // +0x198
};
extern "C" {
extern char lbl_803D617C[];              // light manager
void* memset(void*, int, unsigned);
void fn_802787E8(char*, Light*);          // register a light
}
// Creates the glow light of a pickup (o): a zeroed 0xbc-byte light with a colour chosen by the pickup kind
// (+0x18c: 0x49 / 0x5b pale blue, 0x5c violet, 0x5d orange, otherwise white) at the owner's position (*o + 0x34),
// attenuation 0 / 0 / 0.5 (+0x50, +0x54, +0x58); it is registered, kept in +0x198 and enabled (+0x70 bit 0).
extern "C" void fn_8017D260(Pickup* o)
{
    Light* l = (Light*)::operator new(sizeof(Light));
    memset(l, 0, sizeof(Light));
    Colour col;
    Vec3f pos = o->owner->pos;
    switch (o->kind) {
    case 0x49: case 0x5b: col.Set(0.59f, 0.92f, 0.99f, 1.0f); break;
    case 0x5c: col.Set(0.93f, 0.39f, 0.97f, 1.0f); break;
    case 0x5d: col.Set(1.0f, 0.65f, 0.18f, 1.0f); break;
    default: col.Set(1.0f, 1.0f, 1.0f, 1.0f); break;
    }
    l->col = col;
    l->m4c = 0;
    l->SetPos(pos);
    l->m50 = 0.0f;
    l->m54 = 0.0f;
    l->range = 0.5f;
    fn_802787E8(lbl_803D617C, l);
    o->light = l;
    l->flags |= 1;
}
