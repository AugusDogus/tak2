#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Flags { U32 v; Flags(unsigned x) : v(x) {} Flags(const Flags& o) : v(o.v) {} void operator|=(const Flags& o) { v |= o.v; } };
struct V3i { S32 x, y, z; };
struct ActRec { V3i pos; S32 key; S32 f10; V3i v14; S32 f20; S32 f24; unsigned char b28; unsigned char b29; char pad2a[2]; };
struct Block { S32 key; U32 flags; S32 total; S32 f0c; U32 kind; S32 vals[4]; V3i pos; S32 link;
    U16 asz; U16 sz; unsigned char coll; char name[0x27]; };
struct Mdl { char pad[0xf0]; GP(char) slots[4]; };
struct Layout { char pad[0x28]; S32 off1, off2, nrec, nblk; };
struct Obj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Destroy(int); virtual void w7(); virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27(); virtual void w28(); virtual void w29(); virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36(); virtual void w37(); virtual void w38(); virtual void w39(); virtual void w40(); virtual void w41(); virtual void w42(); virtual void w43(); virtual void w44(); virtual int Valid(); };
extern "C" {
extern GP(char) lbl_80404EDC;
extern char lbl_8034F20C[];
extern char lbl_80353D88[];
extern char lbl_80353D9C[];
extern GP(char) lbl_80405778;
int fn_80054FD4(char*, char*);
int fn_800737E4(char*, int);
char* fn_80099AD4(void*, int, V3i*, int);
void fn_8009C1A0(char*, int);
void fn_8020679C(char*, V3i*);
void fn_80074810(char*, char*, char*);
char* fn_8008855C(char*, char*, int);
int fn_800875EC(int);
char* fn_80087670(int);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8023B620(char*, V3i*, Mtx33*);
int fn_80190DEC(char*, const char*);
void fn_8020206C(char*, char*);
void fn_802020A8(char*, char*);
Flags fn_80087624(int);
char* fn_8007811C(void*);
void fn_80253E3C(char*, char*);
int fn_80273DC8(int, int);
int fn_802A5348(char*, int, int, int, int);
void fn_802A5998(char*, int, int);
void fn_802A5A0C(char*, int, int);
}
static inline void SetRotY(Mtx33& r, float a) {
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
static inline void SetPos(Vec3f& d, const Vec3f& s) { d.Set(s.x, s.y, s.z); }
// Recreate saved actors missing from the level (mask selects the class of actors): pickups from the
// actor records, then data blocks by kind (effect pickup, scripted actor by type, collectable),
// restoring their animation slots. Kind 0 reads id/colour from the record pointer left at the end of
// the first loop, as the original does (owns its literals).
extern "C" void fn_800732C8(char* o, unsigned mask)
{
    Layout* L = F(Layout*, o, 0x20);
    char* D = F(char*, o, 0x18);
    ActRec* rec = (ActRec*)(D + L->off1);
    Block* blk = (Block*)(D + L->off2);
    unsigned char bit = 1 << fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034F20C);
    unsigned i;
    for (i = 0; i < F(Layout*, o, 0x20)->nrec; i++, rec++) {
        if (fn_800737E4(o, rec->key) || !(rec->b28 & bit) || !(rec->key & mask)) continue;
        V3i p = rec->pos;
        char* x = fn_80099AD4(::operator new(0x648), rec->f10, &p, rec->f24);
        F(int, x, 0x600) = rec->f20;
        F(int, x, 0x108) = rec->key;
        fn_8009C1A0(x, rec->b29);
        F32* s = (F32*)(x + 0x2c4);
        if (s[0] == 1.0f && s[1] == 1.0f && s[2] == 1.0f) {
            unsigned short v = F(unsigned short, F(char*, x, 0x80), 2);
            fn_8020679C(x, &rec->v14);
            F(unsigned short, F(char*, x, 0x80), 2) = v;
        }
        fn_80074810(o, lbl_80353D88, x);
    }
    for (i = 0; i < F(Layout*, o, 0x20)->nblk; i++) {
        char* made = 0;
        if (!fn_800737E4(o, blk->key) && (blk->key & mask) && (blk->coll & bit)) {
            switch (blk->kind) {
            case 0: {
                Vec3f zf(0.0f, 0.0f, 0.0f);
                V3i z = *(V3i*)&zf;
                made = fn_80099AD4(::operator new(0x648), blk->f0c, &z, blk->link);
                F(int, made, 0x600) = rec->f20;
                F(int, made, 0x108) = blk->key;
                fn_8009C1A0(made, rec->b29);
                fn_80074810(o, lbl_80353D88, made);
                break;
            }
            case 3: {
                char* x;
                if (blk->asz) {
                    x = fn_8008855C(F(char*, o, 0x38), (char*)blk + 0x60, blk->sz);
                    F(int, x, 0x108) = blk->key;
                } else {
                    char saved[0x20];
                    saved[0] = 0;
                    x = fn_80087670(fn_800875EC(blk->f0c));
                    SetPos(F(Vec3f, x, 0x34), *(Vec3f*)&blk->pos);
                    Mtx33 m;
                    SetRotY(m, 0.0f);
                    fn_8023B620(x, &blk->pos, &m);
                    if (blk->name[0]) {
                        fn_80190DEC(saved, x + 0x1b8);
                        fn_8020206C(x, blk->name);
                        fn_802020A8(x, blk->name);
                    }
                    int l = blk->link;
                    if (l < 0) l = -1;
                    F(int, x, 0x408) = l;
                    if (!((Obj*)x)->Valid()) {
                        if (x) ((Obj*)x)->Destroy(3);
                        break;
                    }
                    if (saved[0]) fn_80190DEC(x + 0x1b8, saved);
                    F(int, x, 0x108) = blk->key;
                    F(Flags, x, 0x10) |= fn_80087624(fn_800875EC(blk->f0c));
                    made = x;
                }
                fn_80074810(o, lbl_80353D9C, x);
                break;
            }
            case 2: {
                char* x = fn_8007811C(::operator new(0x478));
                fn_80253E3C(lbl_80405778, x);
                F(int, x, 0x88) = 1;
                F(int, x, 0x108) = blk->key;
                break;
            }
            case 1:
                break;
            }
            if (made) {
                for (int k = 3; k >= 0; k--) {
                    int v = blk->vals[k];
                    if (!v || F(Mdl*, made, 0x80)->slots[k]) continue;
                    int a = fn_80273DC8(v, 0);
                    int kind = k == 3 ? 0x25 : 0x26;
                    if (fn_802A5348(F(char*, made, 0x80), k, a, kind, 1) && k == 3) {
                        F(unsigned char, F(char*, F(char*, made, 0x80), 0xfc), 4) |= 2;
                        fn_802A5998(F(char*, made, 0x80), 3, 0);
                        fn_802A5A0C(F(char*, made, 0x80), 3, 1);
                    }
                }
            }
        }
        blk = (Block*)((char*)blk + (blk->total + 0x60));
    }
}
