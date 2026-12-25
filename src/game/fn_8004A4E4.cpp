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
struct Level { char d0[4]; S32 id; char d8[0x18]; S32 kind; int Is(int k) { return kind == k; } };
struct Game { char d0[0x3a0]; GP(Level) level; };
struct Options { char d0[0x28]; F32 sound, music; char d30[4]; S32 rumble[2]; };
struct FrontEnd { char d0[0xf0]; S32 twoPads; char df4[0x114 - 0xf4]; Options opt; };
struct LevelRow { char d0[0xc]; S32 music; char d10[0x10]; U32 flags; char d24[0x34 - 0x24]; };
extern "C" {
extern GP(Game) lbl_80404F64;                                   // game globals
extern GP(FrontEnd) lbl_80404EDC;                               // front-end state
extern LevelRow lbl_80399440[];                                 // level table
}
// two players on a split-screen level, or a level of kind 5
#define TWO_PLAYERS() (((lbl_80399440[lbl_80404F64->level->id].flags & 0x80) && lbl_80404EDC->twoPads) || lbl_80404F64->level->Is(5))
extern "C" {
extern GP(char) lbl_80405788;                                   // sound/music manager
int fn_8025BCA4(char*);                                         // output mode, 0 mono, 1 stereo
void fn_8026063C(char*, int);
int fn_80190E70(int);
void fn_8025DC20(char*, int, int, float, float);
}

// Build the "Audio Setting" screen: backdrop, option list, button hints, output mode, volume bars
// and one rumble box per player.
extern "C" void fn_8004A4E4(AudioMenu* p) {
    int lvl = lbl_80404F64->level->id;
    int r = fn_8025BCA4(lbl_80405788);
    switch (r) {
    case 0: p->oldMode = 0; break;
    case 1: p->oldMode = 1; break;
    }
    for (int i = 0; i < 2; i++) p->oldRumble[i] = lbl_80404EDC->opt.rumble[i];
    p->LoadBank("shell\\gadgets.dbl");
    float w = fn_802D2388() * 0.7f;
    float h;
    if (TWO_PLAYERS()) h = fn_802D23D4() * 0.82f;
    else h = fn_802D23D4() * 0.62f;
    p->Init(p->Bank(), 9, 0, 1, 1);
    p->SetOrigin(0.5f, 0.5f);
    p->SetSize(w, h);
    p->SetColor(1.0f, 1.0f, 1.0f, 0.0f);
    p->SetMargin(0.0f, 0.0f, 0.0f, 40.0f);
    p->SetTitleShadow(50.0f, 0.0f, 0.5f);
    p->back.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    p->list.Clear();
    p->list.SetItemShadow(32.0f, -4.0f, 0.0f);
    p->list.SetItemFont(1, 0xff, 2, 2);
    p->list.SetItemGap(1.0f);
    p->list.SetItemColor(0.87f, 0.66f, 0.24f, 1.0f);
    p->list.SetCursorColor(0.643f, 0.651f, 0.929f, 1.0f);
    p->list.SetItemScale(1.1f, 1.1f);
    p->list.AddItem("Audio Setting", 0x102);
    p->list.AddItem("Sound Volume", 0x103);
    p->list.AddItem("Music Volume", 0x104);
    p->list.AddItem("Player 1 Rumble Feature", 0x105);
    if (TWO_PLAYERS()) p->list.AddItem("Player 2 Rumble Feature", 0x107);
    p->list.AddItem("Default", 0x106);
    p->list.AddItem("Done", 0x80000001);
    float lw = p->Width() * 0.4f;
    p->list.SetSize(lw, p->Height() - p->titleH - p->hintsH);
    p->list.SetMargin(4.0f, 4.0f, 4.0f, 4.0f);
    float lx = p->list.Width() * 0.73f;
    p->list.SetPos(lx, p->list.Height() * 0.5f + p->titleH);
    p->hints.Set(0, "Move", p->Bank(), 0x12);
    p->hints.Set(1, "Select", p->Bank(), 0x17);
    p->hints.Set(2, "Cancel", p->Bank(), 0x18);
    p->hints.SetShadow(32.0f, -4.0f, 0.0f);
    p->hints.SetScale(1.0f, 1.0f);
    p->hints.Enable(1);
    p->hints.SetOffset(0, 0.0f, 3.0f);
    p->hints.SetOffset(1, 145.0f, 3.0f);
    p->hints.SetOffset(2, 280.0f, 3.0f);
    float base;
    if (TWO_PLAYERS()) base = 36.0f;
    else base = 0.0f;
    float one = 1.0f;
    p->Width();
    p->list.Width();
    p->list.Height();
    p->title.Init(p->Bank(), 0x23, 0, 1, 1);
    p->title.SetScale(0.8f, 0.8f);
    p->title.SetPos(p->title.Width() * 0.5f - 10.0f, 0.0f);
    p->title.SetColor(one, one, one, one);
    p->title.SetFlags(0x6000);
    p->mode = fn_8025BCA4(lbl_80405788);
    if (p->mode == 1) {
        p->stereo.Init(p->Bank(), 0x26, 0, 1, 1);
        p->mono.Init(p->Bank(), 0x29, 0, 1, 1);
    } else {
        p->stereo.Init(p->Bank(), 0x27, 0, 1, 1);
        p->mono.Init(p->Bank(), 0x28, 0, 1, 1);
    }
    p->stereo.MoveTo(240.0f, base + 57.0f);
    p->stereo.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    p->stereo.SetFlags(0x6000);
    p->mono.MoveTo(330.0f, base + 57.0f);
    p->mono.Reset();
    p->mono.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    p->mono.SetFlags(0x6000);
    Options* o = &lbl_80404EDC->opt;
    p->sound = p->oldSound = o->sound;
    p->music = p->oldMusic = o->music;
    for (int i = 0; i < 10; i++) {
        p->soundOn[i].Init(p->Bank(), 0x25, 0, 1, 1);
        p->soundOff[i].Init(p->Bank(), 0x24, 0, 1, 1);
        p->musicOn[i].Init(p->Bank(), 0x25, 0, 1, 1);
        p->musicOff[i].Init(p->Bank(), 0x24, 0, 1, 1);
    }
    p->LayoutBars();
    int n = TWO_PLAYERS() ? 2 : 1;
    for (int j = 0; j < n; j++) {
        p->rumble[j] = lbl_80404EDC->opt.rumble[j];
        if (p->rumble[j]) {
            p->box[j].Init(p->Bank(), 0x21, 0, 1, 1);
            p->label[j].Init(p->Bank(), 0x1f, 0, 1, 1);
        } else {
            p->box[j].Init(p->Bank(), 0x22, 0, 1, 1);
            p->label[j].Init(p->Bank(), 0x20, 0, 1, 1);
        }
        float y = (float)j * 40.0f + 158.0f + base - (float)j * 5.0f;
        p->box[j].MoveTo(240.0f, y);
        p->label[j].MoveTo(330.0f, y);
        p->box[j].Reset();
        p->box[j].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        p->box[j].SetFlags(0x6000);
        p->label[j].Reset();
        p->label[j].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        p->label[j].SetFlags(0x6000);
    }
    p->body.SetFlags(0x4e20);
    fn_8026063C(lbl_80405788, 0);
    int music = lbl_80399440[lvl].music;
    if (fn_80190E70(music)) fn_8025DC20(lbl_80405788, music, 1, 4.0f, 0.0f);
    PORT_F(S32, lbl_80405788, 0x7c) = 0;
    p->FadeIn(0, 0.75f);
    p->SetActive(1);
}
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=1,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=1,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=1,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1,0x92100020=5
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1,0x92100020=5
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1,0x92100020=5
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RET=fn_80190E70=0
// ppcdiff-run: PPC_RET=fn_80190E70=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x92200148=0,0x9220014c=1,0x80399460=0x80,0x922000f0=1
