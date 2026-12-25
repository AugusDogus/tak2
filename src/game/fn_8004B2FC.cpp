#include "port/types.h"
#include "game/vtab.h"
// Front-end widgets: data first, vptr at +0x198 (g++ 2.95 layout); vtable entry offset 8 + 8 * slot.
// The labels are the implementations: a call on a member object of known type is direct.
struct Widget {
    char raw[0x2c];
    F32 w, h;                                                   // +0x2c
    char d34[0x198 - 0x34];
    VS1(a)
    virtual void Init(void* tex, int id, int a, int b, int c) asm("fn_802D24E4");   // 1
    VS8(b) VS2(c)
    virtual void SetFrame(int id, int a, int b, int c);         // 12
    VS1(d)
    virtual void Reset() asm("fn_802D30D4");                    // 14
    virtual void SetSize(float w, float h) asm("fn_802D3130");  // 15
    VS3(e)
    virtual void SetPos(float x, float y) asm("fn_802D3004");   // 19
    VS1(f)
    virtual void SetOrigin(float x, float y);                   // 21
    VS1(g)
    virtual void SetScale(float x, float y) asm("fn_802D30C8"); // 23
    VS4(h)
    virtual void MoveTo(float x, float y) asm("fn_802D30A8");   // 28
    VS2(i)
    virtual void SetColor(float r, float g, float b, float a) asm("fn_802D32EC");   // 31
    VS8(j) VS8(k) VS1(l)
    virtual void SetFlags(int f) asm("fn_802D31F4");            // 49
    VS1(m)
    virtual void Show();                                        // 51
    VS1(n)
    virtual void Hide();                                        // 53
    VS8(o) VS2(p)
    virtual float Width() asm("fn_802D405C");                   // 64
    virtual float Height() asm("fn_802D4064");                  // 65
};
struct Text : Widget {
    char d19c[0x1ec - 0x19c];
    void SetWidth(float w) asm("fn_802D8B10");
};
struct Hints : Widget {                                         // button hints
    char d19c[0x40a0 - 0x19c];
    void Enable(int on) asm("fn_802C8A14");
    void Set(int i, const char* s, void* tex, int id) asm("fn_802C8A1C");
    void SetShadow(float x, float y, float a) asm("fn_802C8BDC");
    void SetOffset(int i, float x, float y) asm("fn_802C8E28");
};
struct MenuList : Widget {
    char d19c[4];
    Widget body;                                                // +0x1a0
    char d33c[0x2ec0 - 0x33c];
    F32 titleH;                                                 // +0x2ec0
    char d2ec4[0x2f10 - 0x2ec4];
    Widget back;                                                // +0x2f10
    char d30ac[0x5c80 - 0x30ac];
    Text text;                                                  // +0x5c80
    Hints hints;                                                // +0x5e6c
    char d9f0c[0xaaf4 - 0x9f0c];
    F32 hintsH;                                                 // +0xaaf4
    char daaf8[0xab0c - 0xaaf8];
    VS8(q) VS8(r) VS8(s) VS8(t) VS3(u)
    virtual void SetActive(int on);                             // 101
    VS1(v)
    virtual void FadeIn(int a, float t) asm("fn_802CDA1C");     // 103
    VS1(w)
    virtual void SetTitle(const char* s) asm("fn_802CDFF0");    // 105
    virtual void SetTitleColor(float r, float g, float b, float a) asm("fn_802CE024");   // 106
    virtual void SetTitleShadow(float x, float y, float a) asm("fn_802CE048");   // 107
    virtual void SetTitleFont(int a, int b, int c, int d) asm("fn_802CE0A8");   // 108
    VS1(x)
    virtual void LoadBank(const char* name);                    // 110
    VS1(y)
    virtual void* Bank();                                       // 112
    virtual void AddItem(const char* s, int id) asm("fn_802CE8B8");   // 113
    VS8(z) VS2(A)
    virtual void SetItemColor(float r, float g, float b, float a) asm("fn_802CEC3C");   // 124
    virtual void SetCursorColor(float r, float g, float b, float a) asm("fn_802CEC54");   // 125
    virtual void SetItemScale(float x, float y) asm("fn_802CED14");   // 126
    virtual void SetItemFont(int a, int b, int c, int d) asm("fn_802CED24");   // 127
    virtual void SetItemShadow(float x, float y, float a) asm("fn_802CED3C");   // 128
    virtual void SetItemGap(float g) asm("fn_802CED50");        // 129
    VS2(B)
    virtual void SetTextColor(float r, float g, float b, float a) asm("fn_802CED8C");   // 132
    virtual void SetTextShadow(float x, float y, float a) asm("fn_802CEDB0");   // 133
    virtual void SetTextFont(int a, int b, int c, int d) asm("fn_802CEE10");   // 134
    virtual void SetMargin(float a, float b, float c, float d) asm("fn_802CEE34");   // 135
    VS7(C)
    virtual void Select(int id) asm("fn_802CF0E8");             // 143
    VS8(G) VS8(H) VS4(I)                                        // .. 163
};
struct SubMenu : MenuList {
    void Clear() asm("fn_802CE57C");
};
extern "C" float fn_802D2388();                                 // screen width
extern "C" float fn_802D23D4();                                 // screen height
struct AudioMenu : MenuList {                                   // "Audio Setting" screen
    SubMenu list;                                               // +0xab0c
    Widget title;                                               // +0x15618
    Widget stereo;                                              // +0x157b4
    Widget mono;                                                // +0x15950
    Widget box[2];                                              // +0x15aec
    Widget label[2];                                            // +0x15e24
    Widget soundOff[10];                                        // +0x1615c
    Widget soundOn[10];                                         // +0x17174
    Widget musicOn[10];                                         // +0x1818c
    Widget musicOff[10];                                        // +0x191a4
    S32 oldMode;                                                // +0x1a1bc
    S32 oldRumble[2];                                           // +0x1a1c0
    S32 rumble[2];                                              // +0x1a1c8
    F32 oldSound, oldMusic;                                     // +0x1a1d0
    F32 sound, music;                                           // +0x1a1d8
    S32 mode;                                                   // +0x1a1e0
    VS2(D)
    virtual void LayoutBars();                                  // 166
};
struct Level { char d0[4]; S32 id; char d8[0x18]; S32 kind; };
struct Game { char d0[0x3a0]; GP(Level) level; };
struct Options { char d0[0x28]; F32 sound, music; char d30[4]; S32 rumble[2]; };
struct FrontEnd { char d0[0xf0]; S32 twoPads; char df4[0x114 - 0xf4]; Options opt; };
struct LevelRow { char d0[0xc]; S32 music; char d10[0x10]; U32 flags; char d24[0x34 - 0x24]; };
extern "C" {
extern GP(Game) lbl_80404F64;                                   // game globals
extern GP(FrontEnd) lbl_80404EDC;                               // front-end state
extern LevelRow lbl_80399440[];                                 // level table
}
#define TWO_PLAYERS() (((lbl_80399440[lbl_80404F64->level->id].flags & 0x80) && lbl_80404EDC->twoPads) || lbl_80404F64->level->kind == 5)

// Lay out the sound and music volume bars: ten steps each, a lit and an unlit sprite per step,
// of which the one that fits the current volume is shown.
extern "C" void fn_8004B2FC(AudioMenu* p) {
    float base;
    if (TWO_PLAYERS()) base = 36.0f;
    else base = 0.0f;
    for (int i = 0; i < 10; i++) {
        p->soundOn[i].SetFrame(0x25, 0, 1, 1);
        p->soundOn[i].Reset();
        p->soundOn[i].MoveTo(p->soundOn[i].Width() * (float)i + 240.0f, base + 100.0f);
        p->soundOff[i].MoveTo(p->soundOff[i].Width() * (float)i + 240.0f, base + 100.0f);
        p->musicOn[i].MoveTo(p->musicOn[i].Width() * (float)i + 240.0f, base + 130.0f);
        p->musicOff[i].MoveTo(p->musicOff[i].Width() * (float)i + 240.0f, base + 130.0f);
        p->soundOn[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        p->soundOn[i].SetFlags(0x6000);
        p->soundOn[i].Hide();
        p->soundOff[i].SetFrame(0x24, 0, 1, 1);
        p->soundOff[i].Reset();
        p->soundOff[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        p->soundOff[i].SetFlags(0x6000);
        p->soundOff[i].Hide();
        if (i < (int)(p->sound * 10.0f + 0.5f) && p->sound > 0.0f) p->soundOn[i].Show();
        else p->soundOff[i].Show();
        p->musicOn[i].SetFrame(0x25, 0, 1, 1);
        p->musicOn[i].Reset();
        p->musicOn[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        p->musicOn[i].SetFlags(0x6000);
        p->musicOn[i].Hide();
        p->musicOff[i].SetFrame(0x24, 0, 1, 1);
        p->musicOff[i].Reset();
        p->musicOff[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        p->musicOff[i].SetFlags(0x6000);
        p->musicOff[i].Hide();
        if (i < (int)(p->music * 10.0f + 0.5f) && p->music > 0.0f) p->musicOn[i].Show();
        else p->musicOff[i].Show();
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
