// ppcdiff: vstk=0   (the text buffer handed to SetText is filled by the stubbed sprintf)
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x3f000000,a1+0x20=0,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3c000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x3f000000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3c000000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3c000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0,a1+0x10=0 PPC_FEWVALS=3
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
extern "C" F32 lbl_803D5278[];           // frame time
extern "C" char lbl_803D5340[];          // message hub
extern "C" int fn_8018E650(char*, const char*, ...);       // out a1=4   (sprintf)
extern "C" int fn_801C09A4(const char*, float, int, float);     // play a sound
extern "C" void fn_801CA6EC(void*, int, void*, void*, void*);     // post a message
struct Timer {
    S32 modal, slot, done;
    GP(char) vt;
    S32 running;
    F32 left, next;
    GP(Text) text;
    S32 lastPlayed;
    F32 pulse, scale;
};
// Countdown timer display: each whole second below the last announced one ticks and pulses the text for half a
// second, the last second has its own sound once; the text shows minutes and seconds; when the time runs out
// message 0x800ce is posted.
extern "C" void fn_800EE9E8(Timer* s)
{
    char buf[0x40];
    float t = s->left;
    int mins = (int)(t * (1.0f / 60.0f));
    t -= (float)(mins * 60);
    int secs = (int)t;
    if (!(s->left >= s->next) && !(s->left <= 1.5)) {
        fn_801C09A4("Timer", 1.0f, 0, 0.0f);
        s->next -= 1.0f;
        s->pulse = 0.5f;
    }
    if (!s->lastPlayed && !(s->left >= 1.0f)) {
        fn_801C09A4("Bell", 1.0f, 0, 0.0f);
        s->lastPlayed = 1;
    }
    if (!(s->pulse <= 0.0f)) {
        s->pulse -= lbl_803D5278[0];
        s->text->SetScale(s->scale, s->scale + s->pulse * 2.0f);
    } else {
        s->text->SetScale(s->scale, s->scale);
    }
    fn_8018E650(buf, "%s %02d:%02d", "Time:", mins, secs);
    s->text->SetText(buf);
    s->text->Update();
    s->text->Refresh();
    if (!(s->left <= 0.0f) && s->running) {
        s->left -= lbl_803D5278[0];
        if (!(s->left > 0.0f))
            fn_801CA6EC(lbl_803D5340, 0x800ce, 0, 0, 0);
    }
}
