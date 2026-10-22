#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Clock {
    S32 a;                          // +0x00
    S32 pad1;
    S32 b;                          // +0x08
    S32 pad2;
    S32 fps;                        // +0x10
    S32 c;                          // +0x14
    S32 d;                          // +0x18
    F32 frame;                    // +0x1c
    F32 e, f;                     // +0x20, +0x24
    F32 rate;                     // +0x28
    F32 g, h;                     // +0x2c, +0x30
    char pad3[0x8];
    S32 mode;                       // +0x3c
};
extern "C" {
extern char lbl_8034C344[];             // "fonts\\karavan"
extern char lbl_8034C354[];             // " "
extern int lbl_80404EE4, lbl_80404EE8;
extern S32 lbl_803C64B8;
extern Clock lbl_803D525C;
void fn_802C78D8(const char*);          // load font
void fn_802B3F84(S32*);                 // set clear colour
void fn_802B3F94(int);
void fn_802D237C(float, float);
void fn_802D309C(void*, float, float);
void fn_802D3024(void*, float, float);
float fn_802D2388(void);
void fn_802D8B10(void*, float);
void fn_802D7018(void*, const char*);
void fn_802D8A88(void*, float);
void fn_802D8ADC(void*, float);
void fn_802D8AF8(void*, float);
void fn_802D8B20(void*, float);
void fn_802D31F4(void*, int);
void fn_802D2A60(void*);
void fn_8003C794(char*);
void fn_8003C94C(char*);
}

// Front-end init: load the font, clear colour black, set up the text layer at +0x18
// (640x480 virtual screen) and the frame clock (17 ms frames); then go to the title (or
// straight to state 2 when a level is already selected).
extern "C" int fn_8003C460(char* p) {
    fn_802C78D8(lbl_8034C344);
    F(unsigned char, p, 0x16) = 0;
    F(unsigned char, p, 0x14) = 0;
    F(unsigned char, p, 0x15) = 0;
    F(unsigned char, p, 0x17) = 0xff;
    F(int, p, 0xc) = 0;
    int col = F(int, p, 0x14);
    fn_802B3F84(&col);
    fn_802B3F94(1);
    if (lbl_80404EE4 || lbl_80404EE8) {
        F(int, p, 0xee4) = 2;
        fn_8003C94C(p);
        return 1;
    }
    char* t = p + 0x18;
    fn_802D237C(640.0f, 480.0f);
    fn_802D309C(t, 0.5f, 0.5f);
    fn_802D3024(t, 0.5f, 0.5f);
    fn_802D8B10(t, fn_802D2388() * 0.8f);
    fn_802D7018(t, lbl_8034C354);
    fn_802D8A88(t, 31.0f);
    fn_802D8ADC(t, -4.0f);
    fn_802D8AF8(t, -8.0f);
    fn_802D8B20(t, 0.5f);
    fn_802D31F4(t, 5);
    fn_802D2A60(t);
    int fps = 17;
    Clock* k = &lbl_803D525C;
    k->mode = 3;
    k->a = 0;
    k->d = 0;
    k->rate = (float)fps * 0.001f;
    k->h = 0.0f;
    k->b = 0;
    k->fps = fps;
    k->c = 0;
    k->frame = k->rate;
    k->e = 0.0f;
    k->f = 0.0f;
    k->g = 0.0f;
    if (lbl_803C64B8 == -1) {
        fn_8003C794(p);
    } else {
        F(int, p, 0xee4) = 2;
        fn_8003C94C(p);
    }
    return 1;
}
