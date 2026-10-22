#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Screen {
    char data[0x8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Close();           // vtable +0x48
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern char* const lbl_80404F64;              // game globals
extern GP(char) lbl_80405788;              // sound system
extern GP(const char) lbl_80399EDC[];      // current music track
extern const F32 lbl_8034CDBC[];      // 4.0
extern const F32 lbl_8034CDC0[];      // 0.0
void fn_80260484(void*);
void fn_8025B510(void*, int);
void* fn_802383FC(void*);               // movie player constructor
void fn_8023857C(void*, const char*, int);   // open
void fn_802384E8(void*, void (*)(void));
void fn_8004F378(void);
int fn_802386CC(void*, S32*);           // play a frame
void fn_802388AC(void*);                // close
void fn_80238424(void*, int);           // destructor
int fn_80190E70(const char*);           // strlen
void fn_8025DC20(void*, const char*, int, float, float);   // play music
void fn_80066BB8(void*);
void fn_8025B5C0(void*, int);
}

// Play a movie from the menu (blocking), then restore the menu music and state.
extern "C" void fn_800419A8(Screen* s, const char* movie) {
    F(int, lbl_80404EDC, 0xe8) = 1;
    s->Close();
    fn_80260484(lbl_80405788);
    fn_8025B510(lbl_80405788, 1);
    void* mp = fn_802383FC(::operator new(0x14));
    int done = 0;
    fn_8023857C(mp, movie, 1);
    fn_802384E8(mp, fn_8004F378);
    while (!done && fn_802386CC(mp, &done))
        ;
    fn_802388AC(mp);
    if (mp) fn_80238424(mp, 3);
    F(int, lbl_80404EDC, 0xe8) = 0;
    const char* track = lbl_80399EDC[0];
    if (fn_80190E70(track)) fn_8025DC20(lbl_80405788, track, 1, lbl_8034CDBC[0], lbl_8034CDC0[0]);
    char* snd = lbl_80405788;
    char* hud = lbl_80404EDC;
    float z = lbl_8034CDC0[0];
    char* g = lbl_80404F64;
    F(int, snd, 0x7c) = 0;
    F(float, hud, 0xe4) = z;
    fn_80066BB8(g);
    fn_8025B5C0(lbl_80405788, 1);
}
