// ppcdiff-run: PPC_POKE=0x804058bc=3,0x804058c0=0,0x804058e4=0x92000000,0x92000020=0,0x92000010=0x92100000 PPC_RET=fn_802BCDF0=0x92200000
// ppcdiff-run: PPC_POKE=0x804058bc=2,0x804058c0=0x92200000,0x804058e4=0x92000000,0x92000020=0,0x92000010=0x92200000
// ppcdiff-run: PPC_POKE=0x804058bc=1,0x804058c0=0x92200000,0x804058e4=0x92000000,0x92000020=1,0x92000010=0x92100000
// ppcdiff-run: PPC_POKE=0x804058bc=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct V { float x, y, z, a, b, c; unsigned char r, g, bl, al; };
struct P { char pad[0x10]; void* p10; char pad2[0x20 - 0x14]; int i20; };
struct T { char pad[0xb14]; int ib14; };
extern "C" {
extern unsigned lbl_804058BC;
extern T* lbl_804058C0;
extern P* lbl_804058E4;
extern int lbl_804058C4;
extern V lbl_803DA6B4[];
extern float lbl_803847FC[];
T* fn_802BCDF0(P*, char*, int, int);
void fn_802B1920(int, int);
int fn_802B1F64(float);
void fn_80323820(T*, int);
void fn_802BD6CC(P*, int, int*);
void fn_80320AD8(int, int);
void fn_8031F520(void);
void fn_8031EC98(int, int);
void fn_80320980(int, int, unsigned);
void fn_802B1D78(void);
}
struct HW { char pad[0x8000]; union { unsigned char u8; float f32; } fifo; };
#define WGF (((volatile HW*)0xcc000000)->fifo.f32)
#define WGB (((volatile HW*)0xcc000000)->fifo.u8)
extern "C" void fn_802B56C4(void) {
    if (lbl_804058BC) {
        if (!lbl_804058C0) {
            char buf[0x30];
            buf[4] = 0;
            lbl_804058C0 = fn_802BCDF0(lbl_804058E4, buf, 0, 0);
        }
        fn_802B1920(2, 2);
        fn_802B1920(0x1e, fn_802B1F64(lbl_803847FC[0]));
        P* p = lbl_804058E4;
        T* t = lbl_804058C0;
        if (p->i20 == 0 && p->p10 != t) {
            fn_80323820(t, t->ib14);
            p->p10 = t;
        }
        fn_802BD6CC(lbl_804058E4, 1, &lbl_804058C4);
        fn_80320AD8(0xc, 0);
        fn_8031F520();
        fn_8031EC98(9, 1);
        fn_8031EC98(0xb, 1);
        fn_80320980(0xa8, 0, (lbl_804058BC & 0x7fff) << 1);
        unsigned n = lbl_804058BC;
        for (unsigned i = 0; i < n; i++) {
            V* v = &lbl_803DA6B4[i];
            WGF = v->x; WGF = v->y; WGF = v->z;
            WGB = v->r; WGB = v->g; WGB = v->bl; WGB = v->al;
            WGF = v->a; WGF = v->b; WGF = v->c;
            WGB = v->r; WGB = v->g; WGB = v->bl; WGB = v->al;
        }
        fn_802B1D78();
        lbl_804058BC = 0;
    }
}
