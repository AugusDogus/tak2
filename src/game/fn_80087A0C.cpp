#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g, int z = 0)
    {
        data = PORT_NEW_ARR(T, c);
        count = z;
        cap = c;
        grow = g;
        clearOnFree = z;
        f14 = z;
    }
    int Count() const { return count; }
    T& operator[](int i) { return data[i]; }
    int Wrap(int i) const
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return i;
    }
    T& At(int i) { i = Wrap(i); return (*this)[i]; }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
    void Remove(int k, int n = 1)
    {
        if (k < 0) k = count - 1;
        else if (k >= count) return;
        T* at = data + k;
        int tail = count - (k + n);
        if (tail > 0) memmove(at, at + n, tail * sizeof(T));
        count -= n;
        if (clearOnFree) memset(data + count, 0, n * sizeof(T));
    }
};
// Spawned actor record (0x24 bytes): actor, script record, then per-pass start stamps and
// durations (script reader position).
struct Actor;
struct Rec { GP(Actor) actor; GP(char) src; S32 t0, t1, t2; S32 size; S32 d0, d1, d2; };
struct Reader {
    GP(char) pos;
    S32 f4;
    S32 restart;
    int IsOpen() const { return pos != 0; }
    int Pos() const { return (int)pos; }
};
struct Model { char pad[4]; U8 flags; };
struct Body { char pad[0xfc]; GP(Model) model; };
struct ActorBase { char pad[0x10]; U32 flags; char pad14[0x30 - 0x14]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Destroy(int); virtual void w7(); virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27(); virtual void w28(); virtual void w29(); virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36(); virtual void w37(); virtual void w38(); virtual void w39(); virtual void w40(); virtual void w41(); virtual void w42(); virtual void w43(); virtual void w44(); virtual int Wanted(); virtual void PostInit();  };
struct Actor : ActorBase {
    char pad34[0x80 - 0x34];
    GP(Body) body;
    char pad84[0x1fc - 0x84];
    S32 kind;
    char pad200[0x3f8 - 0x200];
    S32 phase[1];
};
struct Flags { U32 v; Flags(const Flags& o) : v(o.v) {} Flags(unsigned x) : v(x) {} };
struct Set { GP(Array<Rec>) arr; S32 ok; };
struct Game { char pad[0x38fc]; GP(char) leapers; };
extern "C" {
extern Reader lbl_803D55F4;              // level script reader
extern GP(Game) lbl_80404F64;
extern GP(char) lbl_80404EDC;            // save data
int fn_801E1C78(Reader*, char*);         // open
char* fn_801E1D38(Reader*);              // first record
char* fn_801E1D70(Reader*);              // next record
int fn_801E1DDC(Reader*, Actor*);
int fn_801E1C98(Reader*);
void fn_801E1C9C(Reader*, char*);
int fn_80054FD4(char*, const char*);
void fn_8029955C(void);                  // keep the loading screen alive
int fn_80088B8C(char*, int, int);
Actor* fn_80087670(char*);               // create actor from record
Flags fn_80087624(char*);
void fn_80088368(Set*, Actor*);
int fn_8020496C(Actor*, int);
void fn_80204A28(Actor*);
void fn_80204A04(Actor*);
int fn_802ABAD4(Body*, int, const char*);// model int property
int fn_8005383C(char*, char*);
void fn_80088748(char*, int, int);
}
static inline int IsNull(void* p) { return p == 0; }

// Load the actors of a level script: create the record array (+0), read every script record and
// spawn its actor (dropping the ones that do not want to exist), link them, then run the timed
// set-up passes (init, attach, post-init), remove actors not present in the current phase
// (per-actor phase mask +0x3f8) and, if a leaper actor is present, register the level's leaper
// data. Returns 0 if the script cannot be opened.
extern "C" int fn_80087A0C(Set* set, char* file)
{
    Actor* a;
    int i;
    set->arr = new Array<Rec>(0x80, 0x80);
    if (!fn_801E1C78(&lbl_803D55F4, file)) return 0;
    set->ok = lbl_803D55F4.IsOpen();
    int phase = fn_80054FD4(lbl_80404EDC + 0x15c, "phase");
    lbl_803D55F4.restart = 0;
    char* src = fn_801E1D38(&lbl_803D55F4);
    if (src) {
        do {
            fn_8029955C();
            if (!fn_80088B8C(src, 0, 0)) {
                Rec r;
                r.src = src;
                a = fn_80087670(src);
                if (a) {
                    fn_801E1DDC(&lbl_803D55F4, a);
                    int keep = a->Wanted();
                    a->flags |= fn_80087624(src).v;
                    if (keep) {
                        r.actor = a;
                        r.size = lbl_803D55F4.pos - r.src;
                        set->arr->Add(r);
                    } else {
                        a->Destroy(3);
                    }
                }
            }
            src = fn_801E1D70(&lbl_803D55F4);
        } while (!IsNull(src));
    }
    lbl_803D55F4.restart = 1;
    fn_801E1C98(&lbl_803D55F4);
    for (i = 0; i < set->arr->Count(); i++) fn_80088368(set, set->arr->At(i).actor);
    lbl_803D55F4.restart = 0;
    for (i = 0; i < set->arr->Count(); i++) {
        fn_8029955C();
        a = set->arr->At(i).actor;
        set->arr->At(i).t0 = lbl_803D55F4.Pos();
        fn_8020496C(a, 0);
        if (a->body->model) {
            a->body->model->flags |= 2;
            fn_80204A28(a);
            a->body->model->flags &= ~2;
        }
        set->arr->At(i).d0 = lbl_803D55F4.Pos() - set->arr->At(i).t0;
    }
    lbl_803D55F4.restart = 0;
    for (i = 0; i < set->arr->Count(); i++) {
        fn_8029955C();
        a = set->arr->At(i).actor;
        set->arr->At(i).t1 = lbl_803D55F4.Pos();
        if (a->body->model) fn_80204A04(a);
        set->arr->At(i).d1 = lbl_803D55F4.Pos() - set->arr->At(i).t1;
    }
    lbl_803D55F4.restart = 0;
    for (i = 0; i < set->arr->Count(); i++) {
        fn_8029955C();
        a = set->arr->At(i).actor;
        set->arr->At(i).t2 = lbl_803D55F4.Pos();
        a->PostInit();
        set->arr->At(i).d2 = lbl_803D55F4.Pos() - set->arr->At(i).t2;
    }
    lbl_803D55F4.restart = 1;
    fn_801E1C9C(&lbl_803D55F4, file);
    for (i = 0; i < set->arr->Count(); i++) {
        fn_8029955C();
        a = set->arr->At(i).actor;
        if (!a->phase[phase]) {
            if (a) a->Destroy(3);
            set->arr->Remove(i);
            i--;
        }
    }
    for (i = 0; i < set->arr->Count(); i++) {
        fn_8029955C();
        a = set->arr->At(i).actor;
        if (a->kind == 0x1f && fn_802ABAD4(a->body, 3, "bLeaper") == 1) {
            fn_80088748(lbl_80404F64->leapers, fn_8005383C(lbl_80404EDC, file), 1);
            break;
        }
    }
    return 1;
}
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0,fn_802ABAD4=1 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1,0x926001fc=0x1f,0x926100fc=0x92620000 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0,fn_802ABAD4=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1,0x926001fc=0x1f,0x926100fc=0 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=0,0x926001fc=0x1e,0x926100fc=0x92620000 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=1,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000,fn_801E1D70=0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_801E1C78=0
// ppcdiff-run: PPC_RET=fn_801E1C78=1,fn_80088B8C=0,fn_80087670=0x92600000,fn_80054FD4=0,fn_801E1D38=0x92900000 PPC_RETSEQ=fn_801E1D70=0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0x92900000/0 PPC_POKE=0x92600080=0x92610000,0x80404F64=0x92400000,0x926003f8=1,0x926100fc=0 PPC_VRET=1
