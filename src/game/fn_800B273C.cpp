#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=1,0x80404F64=0x92100000,0x921003e4=1,0x921003dc=0x92200000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=1,0x80404F64=0x92100000,0x921003e4=1,0x921003dc=0x92200000,0x9220653c=0x41200000 PPC_RET=fn_8023B9F8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=0,a1+0xa7c=0,a1+0x820=0,a1+0x8dc=0,a1+0x8e0=0,a1+0x7c8=0,a1+0x990=0,a1+0x994=0,a1+0xacc=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=5,a1+0x904=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=1,0x80404F64=0x92100000,0x921003e4=1,0x921003dc=0x92200000 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_80368888[], lbl_80368868[], lbl_80368798[], lbl_80368930[];   // vtables of this class
extern char lbl_8034B96C[];              // node name
void fn_80092C0C(char*, int);            // base destructor
void fn_800B64D0(char*);
void fn_800D2E30(char*, float);
void fn_801BB9E0(void*);                 // delete
void fn_801C0E70(char*);
char* fn_8023B9F8(void*, const char*);   // find node
void fn_80287308(void* p);
void fn_80291AE4(void*, int);
void fn_80294BF0(void*);
void fn_802AD470(void*, float);
}
struct Globals {
    char pad[0x3dc]; GP(char) players[2]; U32 count;
    char* Get(U32 i) { return i < count ? (char*)players[i] : 0; }
};
// Destructor of a creature (s): vtables set, fn_800D2E30(0), its five attached effects (+0x990) and two emitters
// (+0xacc) released; kind 6 with +0x904 set also resets player 0's screen-pulse spring (+0x6534 position, +0x6538
// rest, +0x653c speed: both set to 1, one spring step run, restarted at 0.1 once it reaches 8) and applies it to
// the named node; then the group slot, sounds, effects and the buffer +0x7c8 are released and the base destructor
// runs.
struct Player {
    char p0[0x6534]; F32 x, rest, v;
    void Pulse() {
        float zero = 0.0f;   // unused, but fixes the order of the constants
        v += (x - rest) * -0.2f + v * -0.1f;
        x += v;
        if (!(x < 8.0f)) { rest = 0.1f; x = 0.1f; v = 0.0f; }
    }
};
struct Creature {
    char p0[0x30]; GP(char) vt30; char p34[0x190 - 0x34]; GP(char) vt190; char p194[0x1ac - 0x194]; GP(char) vt1ac;
    char p1b0[0x4ac - 0x1b0]; GP(char) vt4ac; char p4b0[0x7c8 - 0x4b0]; GP(void) buf; char p7cc[0x820 - 0x7cc]; S32 f820; S32 kind;
    char p828[0x8dc - 0x828]; GP(void) fx1; GP(void) fx2; S32 f8e4; S32 snd1, snd2; char p8f0[0x904 - 0x8f0]; S32 f904;
    char p908[0x990 - 0x908]; GP(void) trail[5]; char p9a4[0xa7c - 0x9a4]; S32 slot; char pa80[0xacc - 0xa80]; GP(void) eye[2];
};
extern "C" void fn_800B273C(Creature* s, int flags)
{
    s->vt190 = lbl_80368888;
    s->vt1ac = lbl_80368868;
    s->vt4ac = lbl_80368798;
    s->vt30 = lbl_80368930;
    fn_800D2E30((char*)s, 0.0f);
    int i;
    for (i = 0; i < 5; i++)
        if (s->trail[i] != 0) fn_80287308(s->trail[i]);
    for (i = 0; i < 2; i++)
        if (s->eye[i] != 0) fn_80291AE4(s->eye[i], 0);
    if (s->kind == 6 && s->f904 != 0) {
        Globals* g = (Globals*)lbl_80404F64;
        ((Player*)g->Get(0))->x = 1.0f;
        ((Player*)g->Get(0))->rest = 1.0f;
        Player* p = (Player*)g->Get(0);
        p->Pulse();
        char* node = fn_8023B9F8(p, lbl_8034B96C);
        if (node != 0) fn_802AD470(node, p->x);
    }
    if (s->slot != 0) fn_800B64D0((char*)s);
    if (s->f820 != 0) s->f820 = 0;
    fn_801C0E70((char*)&s->snd1);
    fn_801C0E70((char*)&s->snd2);
    if (s->fx1 != 0) fn_80294BF0(s->fx1);
    if (s->fx2 != 0) fn_80294BF0(s->fx2);
    if (s->buf != 0) fn_801BB9E0(s->buf);
    fn_80092C0C((char*)s, flags);
}
