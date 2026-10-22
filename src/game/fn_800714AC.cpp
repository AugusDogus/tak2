#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Blk { int d[8]; };
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual Blk Stamp(); };
struct Gl { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void Save(char*, int); };
struct Fade { int i0, i1, i2, i3, i4, i5, i6; float f0, f1, f2, f3, f4, f5, f6, f7; int pad3c; int steps; int on; };
struct FadeRec { int i0, i1, i2, i3, i4, i5, i6; float f0, f1, f2, f3, f4, f5, f6, f7; int steps; unsigned on : 1; };
struct V3i { int x, y, z; };
struct Layout {
    int magic; char pad4[0x24 - 4]; int off0, off1, off2; int pad30[2]; int off3, off4; int level; int lang;
    V3i pos; char pad54[0x60 - 0x54]; int coll; char pad64[0x68 - 0x64]; float vol1; float vol0;
    char pad70[0x98 - 0x70]; int a; int b;
};
extern "C" {
extern Heap* lbl_804055C0;
extern char* lbl_80404EDC;
extern int lbl_803C64B8[];
extern int lbl_803D6AD8[];
extern Fade lbl_803D525C;
extern char lbl_8034F20C[];
extern char lbl_80353C4C[];
extern char lbl_80353C54[];
extern char lbl_80353C5C[];
void fn_8029955C(void);
void fn_800729BC(char*, char*, char*);
void fn_80275C04(char*, int);
char* fn_8021467C(char*, int);
int fn_80054FD4(char*, char*);
int fn_800552DC(char*, const char*);
void fn_800711F0(char*, int);
void fn_80071210(char*, Blk*);
void fn_80073B24(char*, int);
}
struct Globals { char pad0[0x3dc]; char* players[2]; unsigned count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" Gl* lbl_80404F64;
#define L F(Layout*, o, 0x20)
#define D F(char*, o, 0x18)
// Fill the save record: global state, player data, world settings, fade state, the player's
// position, the collectible kind, a timestamp block and the volumes (the three strings are referenced from a data table too, so extern).
extern "C" void fn_800714AC(char* o)
{
    fn_8029955C();
    lbl_80404F64->Save(D + L->off0, 1);
    fn_8029955C();
    L->magic = 0x68;
    fn_800729BC(o, D + L->off1, D + L->off2);
    fn_80275C04(D + L->off3, 1);
    L->level = lbl_803C64B8[0];
    L->lang = lbl_803D6AD8[0];
    fn_8029955C();
    FadeRec* r = (FadeRec*)(D + L->off4);
    Fade* f = &lbl_803D525C;
    r->i0 = f->i0;
    r->i1 = f->i1;
    r->i2 = f->i2;
    r->i3 = f->i3;
    r->i4 = f->i4;
    r->i5 = f->i5;
    r->i6 = f->i6;
    r->f0 = f->f0;
    r->f1 = f->f1;
    r->f2 = f->f2;
    r->f3 = f->f3;
    r->f4 = f->f4;
    r->f5 = f->f5;
    r->f6 = f->f6;
    r->f7 = f->f7;
    r->steps = f->steps;
    r->on = f->on;
    fn_8029955C();
    char* p = ((Globals*)lbl_80404F64)->Get(0);
    char* q = fn_8021467C(F(char*, p, 0x5bc4) + 0x70, 10);
    L->pos = F(V3i, q, 0x30);
    int k = fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034F20C);
    L->coll = k;
    switch (k) {
    case 0:
        fn_800711F0(o, fn_800552DC(lbl_80404EDC + 0x15c, lbl_80353C4C));
        break;
    case 1:
        fn_800711F0(o, fn_800552DC(lbl_80404EDC + 0x15c, lbl_80353C54));
        break;
    case 2:
        fn_800711F0(o, fn_800552DC(lbl_80404EDC + 0x15c, lbl_80353C5C));
        break;
    }
    Blk t = lbl_804055C0->Stamp();
    fn_80071210(o, &t);
    char* s = lbl_80404EDC + 0x114;
    L->a = F(int, s, 0x30);
    L->b = F(int, s, 0x34);
    L->vol1 = F(float, s, 0x2c);
    L->vol0 = F(float, s, 0x28);
    fn_8029955C();
    fn_80073B24(o, lbl_803C64B8[0]);
    fn_8029955C();
}
