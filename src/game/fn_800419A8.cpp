#include "port/types.h"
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
extern GP(char) gGame;              // HUD
extern char* const gWorld;              // game globals
extern GP(char) gSound;              // sound system
extern GP(const char) lbl_80399EDC[];      // current music track
extern const F32 lbl_8034CDBC[];      // 4.0
extern const F32 lbl_8034CDC0[];      // 0.0
void StreamQueue__Kill(void*);
void fn_8025B510(void*, int);
void* FmvQueue__Construct(void*);               // movie player constructor
int FmvQueue__AddMovie(void*, const char*, int);   // open
int fn_802384E8(void*, void (*)(void));
void fn_8004F378(void);
int fn_802386CC(void*, S32*);           // play a frame
void fn_802388AC(void*);                // close
void FmvQueue__Destroy(void*, int);           // destructor
int strlen(const char*);           // strlen
void fn_8025DC20(void*, const char*, int, float, float);   // play music
void fn_80066BB8(void*);
void fn_8025B5C0(void*, int);
}

// Play a movie from the menu (blocking), then restore the menu music and state.
extern "C" void fn_800419A8(Screen* s, const char* movie) {
    F(int, gGame, 0xe8) = 1;
    s->Close();
    StreamQueue__Kill(gSound);
    fn_8025B510(gSound, 1);
    void* mp = FmvQueue__Construct(::operator new(0x14));
    int done = 0;
    FmvQueue__AddMovie(mp, movie, 1);
    fn_802384E8(mp, fn_8004F378);
    while (!done && fn_802386CC(mp, &done))
        ;
    fn_802388AC(mp);
    if (mp) FmvQueue__Destroy(mp, 3);
    F(int, gGame, 0xe8) = 0;
    const char* track = lbl_80399EDC[0];
    if (strlen(track)) fn_8025DC20(gSound, track, 1, lbl_8034CDBC[0], lbl_8034CDC0[0]);
    char* snd = gSound;
    char* hud = gGame;
    float z = lbl_8034CDC0[0];
    char* g = gWorld;
    F(int, snd, 0x7c) = 0;
    F(float, hud, 0xe4) = z;
    fn_80066BB8(g);
    fn_8025B5C0(gSound, 1);
}
