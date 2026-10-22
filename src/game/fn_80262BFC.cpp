struct S32 { int a[8]; };
struct Inner { char pad[0x6c]; int f6c; };
struct Outer { Inner* in; };
struct B {
    char pad[0xc]; unsigned short s0c; unsigned short pad0e; unsigned s10;
    unsigned i14; unsigned i18;
    S32 s1c; unsigned short h3c[7];
};
#define LO(b, off) (*(unsigned short*)((char*)(b) + (off)))
struct T { int a; int b; };
struct O {
    Outer* o; int i4; int i8; int ic; unsigned short h10, h12, h14, h16, h18, h1a, h1c, h1e;
    S32 s20; unsigned short h40[7]; char pad[0x50 - 0x4e]; char* vt;
};
extern "C" { extern int lbl_804070BC; extern char lbl_80382728[]; }
extern "C" O* fn_80262BFC(O* o, Outer* a, B* b, int c, T* d)
{
    o->i4 = lbl_804070BC;
    o->vt = lbl_80382728;
    o->o = a;
    c = c << 1;
    o->i8 = 0x5622;
    o->i4 = d->a;
    o->i8 = d->b;
    o->ic = c;
    o->h12 = 0;
    o->h10 = b->s0c;
    if (b->s0c) {
        o->h14 = (b->s10 + c) >> 16;
        o->h16 = LO(b, 0x12) + c;
    } else {
        Outer* x = o->o;
        o->h14 = (x->in->f6c * 2 + 2) >> 16;
        o->h16 = x->in->f6c * 2 + 2;
    }
    o->h18 = (b->i14 + c) >> 16;
    o->h1a = LO(b, 0x16) + c;
    o->h1c = (b->i18 + c) >> 16;
    o->h1e = LO(b, 0x1a) + c;
    o->s20 = b->s1c;
    o->h40[0] = b->h3c[0];
    o->h40[1] = b->h3c[1];
    o->h40[2] = b->h3c[2];
    o->h40[3] = b->h3c[3];
    o->h40[4] = b->h3c[4];
    o->h40[5] = b->h3c[5];
    o->h40[6] = b->h3c[6];
    return o;
}
