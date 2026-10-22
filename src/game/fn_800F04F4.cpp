// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;       // game globals (+0x3a0 -> level info, +4 level id)
extern char* lbl_80404EDC;       // options (+0xf0 flag)
extern char lbl_80399440[];      // level table, 0x34-byte records, flags at +0x20
extern const float lbl_8035E268[], lbl_8035E26C[], lbl_8035E270[], lbl_8035E274[], lbl_8035E278[], lbl_8035E27C[];
extern const float lbl_8035E280[], lbl_8035E284[], lbl_8035E288[], lbl_8035E28C[], lbl_8035E290[], lbl_8035E294[];
extern const float lbl_8035E298[], lbl_8035E29C[];
void fn_802D6D08(char*);
void fn_802D6DF4(char*);
void fn_80181284(char*, char*);
}
// Track parameters (0x30 bytes), copied between the template (+4) and the live copies.
struct TrackParams { float a, b, c, d, e, f; int g; float h, i; int j, k, l; };
static inline void CopyTP(TrackParams* d, TrackParams* s) {
    d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e; d->f = s->f;
    d->g = s->g; d->h = s->h; d->i = s->i; d->j = s->j; d->k = s->k; d->l = s->l;
}
#define LEVEL (F(int, F(char*, lbl_80404F64, 0x3a0), 4))
#define LFLAGS (F(unsigned, lbl_80399440, 0x20 + LEVEL * 0x34))

// Constructor of the track-settings block (returns this).
extern "C" char* fn_800F04F4(char* p) {
    {
        char* e = p + 4;
        int n = 2;
        do {
            fn_802D6D08(e + 0x30);
            e += 0x21c;
        } while (n-- != 0);
    }
    char* ha = p + 0x678;
    char* hb = p + 0x864;
    fn_802D6D08(ha);
    fn_802D6D08(hb);
    int kind = 3;
    {
        int on = 0;
        char* opt = lbl_80404EDC;
        unsigned fl = LFLAGS;
        if (fl & 0x10) on = 1;
        else if (F(int, opt, 0xf0) != 0 && (fl & 0x40)) on = 1;
        if (on) kind = 2;
    }
    F(int, p, 0) = 0;
    float a, b;
    if (LFLAGS & 0x2000) { a = lbl_8035E268[0]; b = lbl_8035E26C[0]; }
    else { a = lbl_8035E270[0]; b = lbl_8035E274[0]; }
    F(float, p, 0x4) = a;
    F(float, p, 0x8) = b;
    F(float, p, 0xc) = lbl_8035E278[0];
    F(float, p, 0x10) = lbl_8035E27C[0];
    F(float, p, 0x14) = lbl_8035E280[0];
    F(float, p, 0x18) = lbl_8035E284[0];
    F(float, p, 0x24) = lbl_8035E288[0];
    F(int, p, 0x30) = 0;
    F(int, p, 0x1c) = 0;
    F(float, p, 0x20) = lbl_8035E288[0];
    F(int, p, 0x28) = 0;
    F(int, p, 0x2c) = 0;
    char* pe = p + 0x34;
    fn_802D6DF4(pe);
    if (kind == 2) {
        if (LFLAGS & 0x2000) {
            CopyTP(&F(TrackParams, p, 0x220), &F(TrackParams, p, 0x4));
            fn_80181284(p + 0x250, pe);
            F(float, p, 0x220) = lbl_8035E28C[0];
        } else if (LEVEL == 0x1d) {
            CopyTP(&F(TrackParams, p, 0x220), &F(TrackParams, p, 0x4));
            fn_80181284(p + 0x250, pe);
            F(float, p, 0x220) = lbl_8035E290[0];
        } else {
            CopyTP(&F(TrackParams, p, 0x220), &F(TrackParams, p, 0x4));
            fn_80181284(p + 0x250, pe);
            F(float, p, 0x224) = lbl_8035E294[0];
        }
    } else {
        CopyTP(&F(TrackParams, p, 0x220), &F(TrackParams, p, 0x4));
        char* q = p + 0x250;
        fn_80181284(q, pe);
        float f = lbl_8035E298[0] - F(float, p, 0x220);
        F(int, p, 0x238) = 1;
        F(float, p, 0x43c) = f;
        F(float, p, 0x220) = f;
        CopyTP(&F(TrackParams, p, 0x43c), &F(TrackParams, p, 0x220));
        fn_80181284(p + 0x46c, q);
        F(float, p, 0x440) = F(float, p, 0x440) + (F(float, p, 0x448) + lbl_8035E29C[0]);
    }
    if (LEVEL == 0x18) {
        int (*rows)[4] = (int(*)[4])(p + 0x658);
        int* c1 = (int*)(p + 0xa50);
        int* c2 = (int*)(p + 0xa58);
        for (int i = 0; i < 2; i++) {
            for (int k = 3; k >= 0; k--) rows[i][k] = 0;
            c1[i] = 0;
            c2[i] = 0;
        }
    }
    fn_802D6DF4(ha);
    fn_802D6DF4(hb);
    return p;
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x80404EDC=0x92300000,0x92410004=3,0x803994fc=0x2010,0x923000f0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x80404EDC=0x92300000,0x92410004=0x1d,0x80399a44=0x10,0x923000f0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x80404EDC=0x92300000,0x92410004=4,0x80399530=0x10,0x923000f0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x80404EDC=0x92300000,0x92410004=5,0x80399564=0x40,0x923000f0=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x80404EDC=0x92300000,0x92410004=0x18,0x80399940=0,0x923000f0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x80404EDC=0x92300000,0x92410004=6,0x80399598=0x40,0x923000f0=0
