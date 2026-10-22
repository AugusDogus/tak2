#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920003bc=0,0x920003c4=0,0x920003cc=0,0x920003d4=0,0x920003dc=0,0x920003e4=0,0x920003ec=0,0x920003f4=0,0x920003fc=0,0x920003104=0,0x9200032c=3 PPC_RET=V=1,fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920003bc=0,0x920003c4=0,0x920003cc=0,0x920003d4=0,0x920003dc=0,0x920003e4=0,0x920003ec=0,0x920003f4=0,0x920003fc=0,0x920003104=0,0x9200032c=0 PPC_RET=V=1,fn_802AF10C=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920003bc=0,0x920003c4=0,0x920003cc=0,0x920003d4=0,0x920003dc=0,0x920003e4=0,0x920003ec=0,0x920003f4=0,0x920003fc=0,0x920003104=0,0x9200032c=0x20,0x92006188=0,0x9200618c=0 PPC_RET=V=1
// ppcdiff-run: PPC_RET=V=0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200032c=2
// ppcdiff-run: PPC_RETSEQ=V=0/0/0/1 PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200032c=3
// ppcdiff-run: PPC_RETSEQ=V=0/0/0/1 PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200032c=5
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
extern char lbl_8034EF9C[];              // node name
char* fn_80066874(void);
void fn_800FC350(void*);
void fn_801BC5D8(int, int);
void fn_8023D070(char*);
void fn_8028741C(char*, int);
void fn_802AD2A8(char*);
int fn_802AF10C(void* tbl, GP(char)* out, char* name);   // out a2=1
}
struct State {
    char pad[4];
    VS2(a)
    virtual int Wants(int a, float t);   // 2
    virtual void Enter(int a, float t);  // 3
    VS3(b)
    virtual int Begin();                 // 7
    virtual void End();                  // 8
    virtual int Again();                 // 9
};
struct Player {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c)
    virtual void V17();
    VS2(d)
    virtual void V20();
};
// Reset a player for a (re)spawn: the 19 optional flags at +0x3bc are cleared, the named node's 4x4 matrix is set to
// identity, the screen fade is reset, the two effects +0x6188/+0x618c stopped; then the first of the 12 states at
// +0x40c that accepts (a, t) becomes current (+0x32c; the old one is ended, the new one entered, its begin result
// kept in +0x408), two refresh virtuals run, the player's HUD slot is reset and fn_8023D070 finishes.
extern "C" void fn_80111894(char* pl, int a, float t)
{
    for (int i = 0; i < 0x13; i++) {
        S32* p = F(GP(S32), pl, 0x3bc + i * 4);
        if (p != 0) *p = 0;
    }
    PORT_TEMP0(GP(char), node);
    if (fn_802AF10C(F(GP(void), F(GP(char), pl, 0x80), 0xc), &node, lbl_8034EF9C) != 0) {
        char* n = node;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                F(F32, n, 0x40 + (r * 4 + c) * 4) = (r == c) ? 1.0f : 0.0f;
        fn_802AD2A8(node);
    }
    fn_801BC5D8(0x1b000000, (int)0xff000000);
    if (F(GP(char), pl, 0x6188) != 0) fn_8028741C(F(GP(char), pl, 0x6188), 0);
    if (F(GP(char), pl, 0x618c) != 0) fn_8028741C(F(GP(char), pl, 0x618c), 0);
    for (int i = 0; i <= 0xb; i++) {
        if (F(GP(State), pl, 0x40c + i * 4)->Wants(a, t) == 0) continue;
        S32 cur = F(S32, pl, 0x32c);
        int r;
        if (i != cur) {
            if (cur <= 0xb) F(GP(State), pl, 0x40c + cur * 4)->End();
            F(S32, pl, 0x32c) = i;
            F(GP(State), pl, 0x40c + i * 4)->Enter(a, t);
            r = F(GP(State), pl, 0x40c + F(S32, pl, 0x32c) * 4)->Begin();
        } else {
            F(GP(State), pl, 0x40c + i * 4)->Enter(a, t);
            r = F(GP(State), pl, 0x40c + i * 4)->Again();
        }
        F(S32, pl, 0x408) = r;
        break;
    }
    ((Player*)pl)->V17();
    ((Player*)pl)->V20();
    fn_800FC350(fn_80066874() + (F(S32, pl, 0x60fc) * 0x260 + 0x2d18));
    fn_8023D070(pl);
}
