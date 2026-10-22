#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8010A8D0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff: vstk=0 vfill=3
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId2 { S32 val; S32 mask; };
extern "C" {
extern TypeId2 lbl_803C5DCC[];
extern const F32 lbl_8036167C[];      // 0.0
extern F32 lbl_80361680[];
extern char lbl_8035BB80[], lbl_8036077C[], lbl_80361614[], lbl_80360DEC[], lbl_80361620[], lbl_80361674[];
int fn_8010A8D0(char*, void*);
void fn_8013C2A4(char*, int);
void fn_8013C37C(char*, void*);
void fn_80138B2C(char*);
char* fn_8010F4E0(char*);
char* fn_8021467C(void*, int);
void fn_8000FC28(void*, void*);
void fn_800FE834(char*, int, float);
void fn_801150F4(char*, const char*, int, int);
void fn_8011512C(char*, const char*, float, int);
}
struct Dev { char pad[4]; virtual void s0(void*); virtual void s1(void*); };
struct Mode { char pad[4]; VS5(a) virtual void s5(); };
static inline int Nz(int x) { int r = 0; if (x) r = 1; return r; }
static inline bool IsS(int id, TypeId2* t) { return (id & t->mask) == t->val; }
#define G F(char*, p, 0)

// Reset the controller state p and pick the active mode block (+0x638); returns it.
extern "C" char* fn_8013134C(char* p) {
    int zero = 0;
    char buf[0x18];
    char rec[0x48];
    char tmp[0x130];
    int flag;
    F(int, p, 0x28d4) = 0;
    F(float, p, 0x28d8) = lbl_8036167C[0];
    F(Vec3f, p, 0x2844) = F(Vec3f, G, 0x34);
    F(float, p, 0x27ec) = F(float, G, 0x36c);
    F(Dev*, G, 0x3e4)->s1(buf);
    int found = 0;
    if (F(int, buf, 0xc) != 0) found = fn_8010A8D0(p + 0x1204, buf);
    flag = 1;
    if (found == 0) F(Dev*, G, 0x3bc)->s1(p + 0x2824);
    else F(int, p, 0x2824) = 0;
    if (F(int, p, 0x2824) != 0) {
        F(int, rec, 4) = 0;
        F(Dev*, G, 0x3c0)->s1(rec);
        if (F(unsigned char, rec, 0x22) == 0xff || F(float, rec, 0x18) < lbl_80361680[0]) {
            F(int, p, 0x2824) = 0;
        } else {
            fn_8013C2A4(p, F(int, rec, 4));
            fn_8013C37C(p, rec);
            F(Dev*, G, 0x3e0)->s0(&flag);
        }
    }
    if (F(int, p, 0x2824) == 0) {
        fn_8013C2A4(p, 0);
        F(float, p, 0x2830) = lbl_8036167C[0];
        F(Dev*, G, 0x3e0)->s1(&flag);
    }
    if (F(int, p, 0x2968) != 0) {
        F(int, p, 0x2968) = 0;
        flag = 0;
    }
    F(float, p, 0x28b0) = lbl_8036167C[0];
    F(float, p, 0x28b8) = lbl_8036167C[0];
    F(float, p, 0x28b4) = lbl_8036167C[0];
    F(float, p, 0x2800) = lbl_8036167C[0];
    F(int, p, 0x296c) = -1;
    F(float, p, 0x28e8) = F(float, G, 0x68);
    F(float, p, 0x2970) = lbl_8036167C[0];
    F(int, p, 0x28c0) = 0;
    F(int, p, 0x28c4) = 0;
    F(int, p, 0x28c8) = 0;
    F(int, p, 0x28cc) = 0;
    F(int, p, 0x280c) = 0;
    F(int, p, 0x2810) = 0;
    if (F(unsigned, G, 0x1dc) & 2) {
        char* c = fn_8021467C(F(char*, G, 0x5bc4) + 0x70, 10);
        fn_8000FC28(tmp, F(char*, G, 0x438) + 0x10d4);
        fn_800FE834(c, 0, F(float, tmp, 0x110));
    }
    F(unsigned, G, 0x1dc) &= ~2;
    fn_80138B2C(p);
    char* sel;
    if (found != 0) {
        flag = 0;
        F(Dev*, G, 0x3e0)->s0(&flag);
        sel = p + 0x1204;
    } else if (F(S32*, p, 0x2828) != 0 && IsS(*F(S32*, p, 0x2828), lbl_803C5DCC)) {
        sel = p + 0xf9c;
    } else if (flag == 0) {
        sel = p + 0x137c;
    } else {
        int lv = F(int, F(char*, G, 0x5bf8), 0x1b8);
        if (lv == 10) sel = p + 0x1608;
        else if (lv == 9) sel = p + 0x183c;
        else if (lv == 12) sel = p + 0x1a58;
        else if (lv == 11) sel = p + 0x1be4;
        else if (lv == 14) sel = p + 0x1de4;
        else if (lv == 0x17) sel = p + 0x2634;
        else sel = p + 0x640;
    }
    F(char*, p, 0x638) = F(char*, p, 0x63c) = sel;
    fn_801150F4(G, lbl_8035BB80, Nz(F(int, p, 0x2824)), 0);
    fn_801150F4(G, lbl_8036077C, Nz(flag), 0);
    fn_8011512C(G, lbl_80361614, lbl_8036167C[0], 0);
    fn_8011512C(G, lbl_80360DEC, lbl_8036167C[0], 0);
    fn_8011512C(G, lbl_80361620, lbl_8036167C[0], 0);
    fn_801150F4(G, lbl_80361674, 0, 0);
    F(int, p, 0x2958) = 0;
    F(Mode*, p, 0x638)->s5();
    F(int, F(char*, p, 0x638), 0x104) = 0;
    if (F(char*, p, 0x638) == p + 0x988) {
        char* t = F(char*, G, 0x6364);
        F(char*, G, 0x28) = t;
        if (t) F(unsigned, t, 0x10c) |= 0x10000;
    } else {
        char* t = fn_8010F4E0(G);
        F(char*, G, 0x28) = t;
        if (t) F(unsigned, t, 0x10c) |= 0x10000;
    }
    return F(char*, p, 0x638);
}
