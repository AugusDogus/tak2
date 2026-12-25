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
};
struct SubMenu : MenuList {
    void Clear() asm("fn_802CE57C");
};
extern "C" float fn_802D2388();                                 // screen width
extern "C" float fn_802D23D4();                                 // screen height
struct PickGameMenu : MenuList {
    Text title;                                                 // +0xab0c
    SubMenu games;                                              // +0xacf8
    SubMenu slots;                                              // +0x15804
    Hints hints2;                                               // +0x20310
};
extern "C" {
extern S32 lbl_80404E94;
void fn_801C09A4(const char*, int, float, float);               // play a sound
}

// "Pick a Game" screen: build its widgets (backdrop, title, button hints, game list, slot list);
// `newGame` adds the "New Game" entry.
extern "C" void fn_800435B0(PickGameMenu* p, int newGame) {
    p->LoadBank("shell\\gadgets.dbl");
    p->Init(p->Bank(), 9, 0, 1, 1);
    p->SetTitleShadow(56.0f, -4.0f, 0.5f);
    p->SetTitleFont(1, 0xff, 2, 2);
    p->SetSize(fn_802D2388() * 0.7f, fn_802D23D4() * 0.62f);
    p->FadeIn(0, 0.75f);
    p->SetActive(1);
    p->SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    p->SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    p->back.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    p->SetMargin(0.0f, 0.0f, 0.0f, 40.0f);
    p->SetFlags(0x6000);
    p->hints.Set(0, "Move", p->Bank(), 0x12);
    p->hints.Set(1, "Select", p->Bank(), 0x17);
    if (lbl_80404E94 == 0) p->hints.Set(2, "Back", p->Bank(), 0x18);
    p->hints.Set(3, "Delete", p->Bank(), 0x16);
    p->hints.SetScale(1.0f, 1.25f);
    p->hints.SetShadow(28.0f, -4.0f, 0.0f);
    p->games.Clear();
    p->games.SetMargin(16.0f, 16.0f, 16.0f, 16.0f);
    p->games.SetPos(p->w * 0.2f, p->h * 0.58f);
    p->games.SetSize(p->w * 0.3f, p->h * 0.7f);
    p->games.SetItemShadow(32.0f, -4.0f, 0.0f);
    p->games.SetItemFont(0, 0xff, 2, 2);
    p->games.SetItemScale(1.0f, 1.0f);
    p->games.SetItemColor(0.87f, 0.66f, 0.24f, 1.0f);
    p->games.SetCursorColor(0.91f, 0.79f, 0.55f, 1.0f);
    p->games.SetTitle("Pick a Game");
    p->games.SetTitleShadow(40.0f, -4.0f, 0.5f);
    p->games.SetTitleFont(1, 0xff, 2, 2);
    p->games.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    if (newGame) p->games.AddItem("New Game", 0x213);
    p->games.AddItem("Game 1", 0x210);
    p->games.AddItem("Game 2", 0x211);
    p->games.AddItem("Game 3", 0x212);
    p->games.Select(0x210);
    p->games.FadeIn(0, 0.0f);
    p->slots.Clear();
    p->slots.SetMargin(16.0f, 16.0f, 16.0f, 16.0f);
    p->slots.SetPos(p->w * 0.65f, p->h * 0.58f);
    p->slots.SetSize(p->w * 0.6f, p->h * 0.7f);
    p->slots.SetTitleShadow(40.0f, -4.0f, 0.5f);
    p->slots.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    p->slots.SetTextColor(1.0f, 0.75f, 0.3f, 1.0f);
    p->slots.SetTextShadow(32.0f, -4.0f, 0.5f);
    p->slots.SetTextFont(1, 0xff, 2, 2);
    p->slots.FadeIn(0, 0.0f);
    p->slots.text.SetWidth(p->w * 0.6f);
    fn_801C09A4("menu_fade2", 0, 1.0f, 0.0f);
}
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404E94=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x80404E94=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x80404E94=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80404E94=0,0x9200002c=0x44200000,0x92000030=0x43f00000,0x92000034=0x40e00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x80404E94=1,0x9200002c=0x43a00000,0x92000030=0x43700000,0x92000034=0x3f800000
