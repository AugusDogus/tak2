#include "port/types.h"
// Frame clock.
struct Clock {
    S32 frame;            // +0
    U32 now, last, delta; // +4
    U32 stepMs;           // +0x10
    S32 prevMs, ms;
    F32 dt;               // +0x1c
    F32 prevTime, time;
    F32 scaledDt;         // +0x28
    F32 prevScaled, scaled;
    F32 x34, x38;
    S32 mode;             // +0x3c
    void Reset(unsigned step)
    {
        frame = 0; last = 0; stepMs = step; prevMs = 0; ms = 0; dt = (float)step * 0.001f; prevTime = 0.0f; time = 0.0f; scaledDt = (float)step * 0.001f; prevScaled = 0.0f; scaled = 0.0f; mode = 3;
    }
};
struct Color { U8 r, g, b, a; };
struct TextLayer { char p[0x1ec]; };
struct Title {
    char p0[0xc];
    S32 sprites;                        // +0xc
    char p10[4];
    Color clear;                        // +0x14
    TextLayer text;                     // +0x18
    char p204[0xee4 - 0x204];
    S32 state;                          // +0xee4
};
extern "C" {
extern S32 lbl_80404EE4, lbl_80404EE8;
extern S32 gRequestedLevel[];
extern Clock gTime;
void fn_802C78D8(const char*);          // load font
void fn_802B3F84(Color*);               // set clear colour
void fn_802B3F94(int);
void fn_802D237C(float, float);
void CMenuItem_SetSize(TextLayer*, float, float);
void fn_802D3024(TextLayer*, float, float);
float GetScreenWidthF(void);
void fn_802D8B10(TextLayer*, float);
void CTextItem_SetText(TextLayer*, const char*);
void fn_802D8A88(TextLayer*, float);
void fn_802D8ADC(TextLayer*, float);
void fn_802D8AF8(TextLayer*, float);
void fn_802D8B20(TextLayer*, float);
void fn_802D31F4(TextLayer*, int);
void CMenuItem_Draw(TextLayer*);
void fn_8003C794(Title*);
void fn_8003C94C(Title*);
}

// Front-end init: load the font, clear colour black, set up the text layer at +0x18
// (640x480 virtual screen) and the frame clock (17 ms frames); then go to the title (or
// straight to state 2 when a level is already selected).
extern "C" int fn_8003C460(Title* p) {
    fn_802C78D8("fonts\\karavan");
    p->sprites = 0;
    p->clear.r = 0;
    p->clear.g = 0;
    p->clear.b = 0;
    p->clear.a = 0xff;
    Color col = p->clear;
    fn_802B3F84(&col);
    fn_802B3F94(1);
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        TextLayer* t = &p->text;
        fn_802D237C(640.0f, 480.0f);
        CMenuItem_SetSize(t, 0.5f, 0.5f);
        fn_802D3024(t, 0.5f, 0.5f);
        fn_802D8B10(t, GetScreenWidthF() * 0.8f);
        CTextItem_SetText(t, " ");
        fn_802D8A88(t, 31.0f);
        fn_802D8ADC(t, -4.0f);
        fn_802D8AF8(t, -8.0f);
        fn_802D8B20(t, 0.5f);
        fn_802D31F4(t, 5);
        CMenuItem_Draw(t);
        gTime.Reset(17);
        if (gRequestedLevel[0] == -1) {
            fn_8003C794(p);
        } else {
            p->state = 2;
            fn_8003C94C(p);
        }
    } else {
        p->state = 2;
        fn_8003C94C(p);
    }
    return 1;
}
