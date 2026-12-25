// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=0x804050E4=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0xc0a00000
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x40600000,0x80404F64=0x92100000,0x92100034=1,a1+0=0
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x40600000,0x80404F64=0x92100000,0x92100034=1,a1+0=1,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x40200000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=0
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x3fc00000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x3f000000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0xbf000000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x41200000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x804050E4=0,0x80404F64=0x92100000,0x92100034=0 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct Text {
    char pad[0x198];
    VS6(a)
    virtual void Refresh();                              // 6
    VS5(b)
    virtual void SetImage(int id, int a, int b, int c);  // 12
    VS6(c)
    virtual void SetPos(float x, float y);               // 19
    VS3(d)
    virtual void SetScale(float x, float y);             // 23
    VS3(e)
    virtual void SetAnchor(float x, float y);            // 27
    VS5(f)
    virtual void SetColour(U32 c);                       // 33
    VS8(g) VS8(h) VS2(i)
    virtual void Update();                               // 52
    VS8(j)
    virtual void Init(int a, int b, int c, int d);       // 61
    VS8(k) VS8(l) VS8(m) VS8(n) VS8(o)
    virtual void SetText(const char* s);                 // 102
};
struct Game { char pad[0x34]; S32 cutscene; };

extern "C" S32 lbl_804050E4;             // paused
extern "C" GP(Game) lbl_80404F64;
extern "C" U32 lbl_803D5268[];          // frame time in ms
struct Countdown {
    S32 modal, slot, done;
    GP(char) vt;
    S32 running;
    F32 left;
    GP(Text) image;
};
// Update of the start countdown, not while paused: below -1 it is finished. Unless a cutscene runs and the
// countdown is not modal, the digit image of the current second (3, 2, 1, go = 0x19..0x16) is shown and the widget
// refreshed; while running the time drops by the frame time, and once below 0 it is parked at -2.
extern "C" void fn_800EE2E8(Countdown* o)
{
    if (lbl_804050E4) return;
    if ((int)o->left < -1) {
        o->done = 1;
        return;
    }
    if (lbl_80404F64->cutscene && !o->modal) return;
    if ((int)o->left == 3) o->image->SetImage(0x19, 0, 1, 1);
    if ((int)o->left == 2) o->image->SetImage(0x18, 0, 1, 1);
    if ((int)o->left == 1) o->image->SetImage(0x17, 0, 1, 1);
    if ((int)o->left == 0) o->image->SetImage(0x16, 0, 1, 1);
    o->image->Update();
    o->image->Refresh();
    if (o->running) o->left -= (float)lbl_803D5268[0] * 0.001f;
    if ((int)o->left < 0) o->left = -2.0f;
}
