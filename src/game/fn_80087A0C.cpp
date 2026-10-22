#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Spawned actor record (0x24 bytes): actor, script record, then per-pass start stamps and
// durations (script reader position).
struct Rec { GP(char) actor; GP(char) src; S32 t0, t1, t2; S32 size; S32 d0, d1, d2; };
struct RecArray { GP(Rec) data; S32 count; S32 cap; S32 grow; S32 clearOnFree; S32 f14; };
struct Reader { GP(char) pos; S32 f4; S32 restart; };
struct Actor { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Destroy(int); virtual void w7(); virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27(); virtual void w28(); virtual void w29(); virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36(); virtual void w37(); virtual void w38(); virtual void w39(); virtual void w40(); virtual void w41(); virtual void w42(); virtual void w43(); virtual void w44(); virtual int Wanted(); virtual void PostInit(); };
struct Flags { U32 v; Flags(const Flags& o) : v(o.v) {} Flags(unsigned x) : v(x) {} };
extern "C" {
extern Reader lbl_803D55F4;              // level script reader
extern S32 lbl_803D55FC;
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;               // save data
extern char lbl_8034F20C[];              // "phase"
extern char lbl_80355060[];              // "bLeaper"
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
int fn_801E1C78(Reader*, char*);         // open
char* fn_801E1D38(Reader*);              // first record
char* fn_801E1D70(Reader*);              // next record
void fn_801E1DDC(Reader*, char*);
void fn_801E1C98(Reader*);
void fn_801E1C9C(Reader*, char*);
int fn_80054FD4(char*, char*);
void fn_8029955C(void);                  // keep the loading screen alive
int fn_80088B8C(char*, int, int);
char* fn_80087670(char*);                // create actor from record
Flags fn_80087624(char*);
void fn_80088368(void*, char*);
void fn_8020496C(char*, int);
void fn_80204A28(char*);
void fn_80204A04(char*);
int fn_802ABAD4(char*, int, char*);      // model int property
int fn_8005383C(char*, char*);
void fn_80088748(char*, int, int);
}
static inline Rec* At(RecArray* a, int i)
{
    while (i < 0) i += a->count;
    while (i >= a->count) i -= a->count;
    return &a->data[i];
}
static inline void Append(RecArray* a, const Rec& r)
{
    int i = a->count;
    if (a->count == a->cap) {
        int oldSize = i * sizeof(Rec);
        int newSize = (a->count + a->grow) * sizeof(Rec);
        Rec* nd = (Rec*)new char[newSize];
        if (!nd) return;
        if (a->data) {
            memcpy(nd, a->data, oldSize);
            if (a->data) delete (char*)a->data;
        }
        a->data = nd;
        a->cap = a->cap + a->grow;
        if (a->clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
    }
    Rec* at = a->data + i;
    int tail = a->count - i;
    if (tail) memmove(at + 1, at, tail * sizeof(Rec));
    *at = r;
    a->count++;
}
static inline void RemoveAt(RecArray* a, int i)
{
    if (i < 0) i = a->count - 1;
    else if (i >= a->count) return;
    Rec* at = a->data + i;
    int n = a->count - (i + 1);
    if (n > 0) memmove(at, at + 1, n * sizeof(Rec));
    a->count--;
    if (a->clearOnFree) memset(a->data + a->count, 0, sizeof(Rec));
}

// Load the actors of a level script: create the record array (+0), read every script record and
// spawn its actor (dropping the ones that do not want to exist), link them, then run the timed
// set-up passes (init, attach, post-init), remove actors not present in the current phase
// (per-actor phase mask +0x3f8) and, if a leaper actor is present, register the level's leaper
// data. Returns 0 if the script cannot be opened.
extern "C" int fn_80087A0C(GP(char)* set, char* file)
{
    RecArray* arr = (RecArray*)::operator new(sizeof(RecArray));
    arr->data = new Rec[0x80];
    set[0] = (char*)arr;
    arr->grow = 0x80;
    arr->count = 0;
    arr->cap = 0x80;
    arr->clearOnFree = 0;
    arr->f14 = 0;
    if (!fn_801E1C78(&lbl_803D55F4, file)) return 0;
    int has = 1;
    if (!lbl_803D55F4.pos) has = 0;
    ((S32*)set)[1] = has;
    int phase = fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034F20C);
    lbl_803D55F4.restart = 0;
    for (char* src = fn_801E1D38(&lbl_803D55F4); src; src = fn_801E1D70(&lbl_803D55F4)) {
        fn_8029955C();
        if (fn_80088B8C(src, 0, 0)) continue;
        Rec r;
        r.src = src;
        char* a = fn_80087670(src);
        if (!a) continue;
        fn_801E1DDC(&lbl_803D55F4, a);
        int keep = ((Actor*)a)->Wanted();
        Flags f = fn_80087624(src);
        F(unsigned, a, 0x10) |= f.v;
        if (keep) {
            r.actor = a;
            r.size = lbl_803D55F4.pos - r.src;
            Append((RecArray*)set[0], r);
        } else {
            ((Actor*)a)->Destroy(3);
        }
    }
    lbl_803D55F4.restart = 1;
    fn_801E1C98(&lbl_803D55F4);
    for (int i = 0; i < ((RecArray*)set[0])->count; i++) fn_80088368(set, At((RecArray*)set[0], i)->actor);
    lbl_803D55FC = 0;
    for (int i = 0; i < ((RecArray*)set[0])->count; i++) {
        fn_8029955C();
        char* a = At((RecArray*)set[0], i)->actor;
        At((RecArray*)set[0], i)->t0 = (int)lbl_803D55F4.pos;
        fn_8020496C(a, 0);
        char* m = F(char*, F(char*, a, 0x80), 0xfc);
        if (m) {
            F(unsigned char, m, 4) |= 2;
            fn_80204A28(a);
            F(unsigned char, F(char*, F(char*, a, 0x80), 0xfc), 4) &= 0xfd;
        }
        At((RecArray*)set[0], i)->d0 = (int)lbl_803D55F4.pos - At((RecArray*)set[0], i)->t0;
    }
    lbl_803D55FC = 0;
    for (int i = 0; i < ((RecArray*)set[0])->count; i++) {
        fn_8029955C();
        char* a = At((RecArray*)set[0], i)->actor;
        At((RecArray*)set[0], i)->t1 = (int)lbl_803D55F4.pos;
        if (F(char*, F(char*, a, 0x80), 0xfc)) fn_80204A04(a);
        At((RecArray*)set[0], i)->d1 = (int)lbl_803D55F4.pos - At((RecArray*)set[0], i)->t1;
    }
    lbl_803D55FC = 0;
    for (int i = 0; i < ((RecArray*)set[0])->count; i++) {
        fn_8029955C();
        char* a = At((RecArray*)set[0], i)->actor;
        At((RecArray*)set[0], i)->t2 = (int)lbl_803D55F4.pos;
        ((Actor*)a)->PostInit();
        At((RecArray*)set[0], i)->d2 = (int)lbl_803D55F4.pos - At((RecArray*)set[0], i)->t2;
    }
    lbl_803D55F4.restart = 1;
    fn_801E1C9C(&lbl_803D55F4, file);
    for (int i = 0; i < ((RecArray*)set[0])->count; i++) {
        fn_8029955C();
        char* a = At((RecArray*)set[0], i)->actor;
        if (!((S32*)(a + 0x3f8))[phase]) {
            if (a) ((Actor*)a)->Destroy(3);
            RemoveAt((RecArray*)set[0], i);
            i--;
        }
    }
    for (int i = 0; i < ((RecArray*)set[0])->count; i++) {
        fn_8029955C();
        char* a = At((RecArray*)set[0], i)->actor;
        if (F(int, a, 0x1fc) == 0x1f && fn_802ABAD4(F(char*, a, 0x80), 3, lbl_80355060) == 1) {
            char* reg = F(char*, lbl_80404F64, 0x38fc);
            fn_80088748(reg, fn_8005383C(lbl_80404EDC, file), 1);
            break;
        }
    }
    return 1;
}
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0,fn_802ABAD4=1 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1,0x926001fc=0x1f,0x926100fc=0x92620000 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0,fn_802ABAD4=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1,0x926001fc=0x1f,0x926100fc=0 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=0,0x926001fc=0x1e,0x926100fc=0x92620000 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=1,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=0
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000 PPC_RETSEQ=fn_801E1D70=0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1,0x926100fc=0 PPC_VRET=1
