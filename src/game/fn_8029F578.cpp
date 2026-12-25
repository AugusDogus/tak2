struct S48 { int a[12]; };
struct S32 { int a[8]; };
struct S16 { int a[4]; };
struct R {
    char pad[8]; unsigned flags; char pad1[6]; unsigned short h12, h14; char pad2[2]; int h;
    char pad3[0xc]; S48 s28; char pad4[4]; S32 s5c; char pad5[0x80 - 0x7c]; S16 s80;
};
extern "C" {
extern char* gEzInstances[];
extern S32 lbl_803D6AB4;
extern S16 lbl_803A9084;
}
extern "C" int fn_8029F578(int h, int a, int b, int flags, S48* c, S32* d, S16* e)
{
    R* r = (R*)(gEzInstances[0] + ((unsigned)h >> 16) * 0x94);
    if (r->h != h) return 0;
    if (flags & 0x10) {
        r->flags &= ~2;
        d = &lbl_803D6AB4;
    }
    if (flags & 8) {
        r->flags &= ~4;
        e = &lbl_803A9084;
        flags |= 0x20;
    }
    if (a != 0xffff) r->h12 = a;
    if (b != 0xffff) r->h14 = b;
    if (c) r->s28 = *c;
    if (d) {
        r->s5c = *d;
        r->flags = (r->flags & ~0x10u) | (flags & 0x10);
    }
    if (e) {
        r->s80 = *e;
        unsigned f = (r->flags & ~0x28u) | (flags & 0x28);
        r->flags = f;
        if (!(f & 0x20)) {
            if (e->a[0] == e->a[1] && e->a[0] == e->a[2] && e->a[0] == e->a[3]) r->flags = f | 0x20;
        }
    }
    return 1;
}
