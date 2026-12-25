#include "port/types.h"
#include "game/vtab.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-sweep: poke=0x92301004 PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000,0x92301004=0x17,0x923080b4=0xc
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000,0x92301004=0x17,0x923080b4=0xd
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000,0x92301004=0x17,0x923080b4=0xc,0x923003e4=2
struct Panel {                          // widget with a title, vptr at 0x198
    char pad0[0x198];
    VS1(a)
    virtual void Init(void* tex, int id, int, int, int);                // 0x10
    VS8(b) VS5(c)
    virtual void SetSize(float w, float h);                             // 0x80
    VS5(d)
    virtual void SetScale(float x, float y);                            // 0xb0
    VS8(e) VS1(f)
    virtual void SetColor(float r, float g, float b, float a);          // 0x100
    VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS5(o)
    virtual void SetActive(int on);                                     // 0x330
    VS1(p)
    virtual void Fade(int on, float time);                              // 0x340
    VS1(q)
    virtual void SetTitle(const char* text);                            // 0x350
    virtual void SetTitleColor(float r, float g, float b, float a);     // 0x358
    virtual void SetTitleFont(float size, float spacing, float scale);  // 0x360
    virtual void SetTitleShadow(int, int, int, int);                    // 0x368
    VS1(r)
    virtual void LoadBank(const char* name);                            // 0x378
    VS1(s)
    virtual char* Bank();                                               // 0x388
    VS8(t) VS8(u) VS6(v)
    virtual void SetMargins(float, float, float, float);                // 0x440
};
struct Widget {
    char pad0[0x19c];
};
struct ButtonList {                     // button icon + text table
    char pad0[4];
};
struct InfoScreen : Panel {
    char pad19c[4];
    Widget frame;                       // 0x1a0
    char pad33c[0x2b84];
    F32 top;                            // 0x2ec0
    char pad2ec4[0x4c];
    Widget title;                       // 0x2f10
    char pad30ac[0x2dc0];
    char back[0x4ca0];                  // 0x5e6c
    ButtonList list;                    // 0xab0c
};
struct Level {
    char pad0[4];
    S32 id;                             // 4
};
struct Player {
    char pad0[0x60b4];
    S32 form;                           // 0x60b4
};
struct Game {
    char pad0[0x3a0];
    GP(Level) level;                    // 0x3a0
    char pad3a4[0x38];
    GP(Player) players[2];              // 0x3dc
    U32 playerCount;                    // 0x3e4
    GP(Player) Get(U32 i) { if (i < playerCount) return players[i]; return 0; }
};

extern "C" {
extern GP(Game) lbl_80404F64;
void fn_802D32EC(Widget*, float, float, float, float);
void fn_802CE57C(ButtonList*);
void fn_802CED3C(ButtonList*, float, float, float);
void fn_802CED24(ButtonList*, int, int, int, int);
void fn_802CED50(ButtonList*, float);
void fn_802CEC3C(ButtonList*, float, float, float, float);
void fn_802CEC54(ButtonList*, float, float, float, float);
void fn_802CED14(ButtonList*, float, float);
void fn_802D30A8(ButtonList*, float, float);
void fn_802CE8B8(ButtonList*, const char*, int);
void fn_802CF2AC(ButtonList*, int);
float fn_802D2388(void);
float fn_802D23D4(void);
float fn_802D4064(ButtonList*);
void fn_802D3004(ButtonList*, float, float);
void fn_802CF2C4(ButtonList*, int, void*, int, int);
void fn_802CF37C(ButtonList*, int, float, float);
void fn_802CF414(ButtonList*, int, float, float);
void fn_802CF2B8(ButtonList*, float);
void fn_802CEE34(ButtonList*, float, float, float, float);
void fn_802C8A1C(char*, int, const char*, void*, int);
void fn_802D31F4(Widget*, int);
}

// Control help panel layout (the extras level list): the title/label ids shown depend on the
// current level; then the shared label bank, sprite strip and flags.
extern "C" void fn_8004C9D4(InfoScreen* s) {
    float w, h;
    s->LoadBank("shell\\gadgets.dbl");
    s->Init(s->Bank(), 9, 0, 1, 1);
    const char* title = "Control Information";
    s->SetScale(0.5f, 0.5f);
    s->SetTitle(title);
    s->SetTitleFont(48.0f, -4.0f, 0.5f);
    s->SetTitleShadow(1, 0xff, 2, 2);
    s->SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    s->SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    s->SetMargins(0.0f, 0.0f, 0.0f, 40.0f);
    fn_802D32EC(&s->title, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802CE57C(&s->list);
    fn_802CED3C(&s->list, 28.0f, -4.0f, 0.0f);
    fn_802CED24(&s->list, 1, 0xff, 2, 2);
    fn_802CED50(&s->list, 0.5f);
    fn_802CEC3C(&s->list, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CEC54(&s->list, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CED14(&s->list, 1.0f, 1.0f);
    fn_802D30A8(&s->list, 0.0f, 0.0f);
    Player* player = lbl_80404F64->Get(0);
    switch (lbl_80404F64->level->id) {
    case 0x28:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Turn/Pitch in Air", 0x120);
        fn_802CE8B8(&s->list, "Jump/Glide", 0x119);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x21:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Turn/Aim", 0x120);
        fn_802CE8B8(&s->list, "Shoot", 0x118);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x29:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Turn/Aim", 0x120);
        fn_802CE8B8(&s->list, "Launch Flea", 0x119);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 9:
    case 0x25:
        fn_802CE8B8(&s->list, "Launch Stone", 0x118);
        fn_802CE8B8(&s->list, "Brake/Back up", 0x11a);
        fn_802CE8B8(&s->list, "Gas", 0x119);
        fn_802CE8B8(&s->list, "Turn/Pitch in Air", 0x120);
        fn_802CE8B8(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x1c:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Turn", 0x120);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x1d:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Turn/Move", 0x120);
        fn_802CE8B8(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x24:
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Turn/Move", 0x120);
        fn_802CE8B8(&s->list, "Attack", 0x118);
        fn_802CE8B8(&s->list, "Grenade", 0x117);
        fn_802CE8B8(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x23:
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Turn/Move", 0x120);
        fn_802CE8B8(&s->list, "Attack", 0x118);
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x22:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Turn/Move", 0x120);
        fn_802CE8B8(&s->list, "Tongue Grab", 0x118);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 8:
        fn_802CE8B8(&s->list, "Attack", 0x118);
        // fall through
    case 2:
    case 0x26:
    case 0x27:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Duck", 0x11a);
        fn_802CE8B8(&s->list, "Turn/Speed Control", 0x120);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x15:
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Duck", 0x11a);
        fn_802CE8B8(&s->list, "Turn/Speed Control", 0x120);
        fn_802CE8B8(&s->list, "Juju hover", 0x11c);
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x18:
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Brake", 0x117);
        fn_802CE8B8(&s->list, "Turn Left/Right", 0x120);
        fn_802CE8B8(&s->list, "Attack", 0x118);
        fn_802CF2AC(&s->list, 1);
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x1e:
    case 0x20:
        fn_802CE8B8(&s->list, "Turn/Move", 0x120);
        fn_802CE8B8(&s->list, "Attack", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x1f:
        fn_802CE8B8(&s->list, "Turn/Move", 0x120);
        fn_802CE8B8(&s->list, "Attack", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Mana Boost", 0x11c);
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x19:
    case 0x1a:
    case 0x1b:
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Grind", 0x117);
        fn_802CE8B8(&s->list, "Turn/Brake", 0x120);
        fn_802CE8B8(&s->list, "Grab", 0x118);
        fn_802CE8B8(&s->list, "Drift Left In Air", 0x11e);
        fn_802CE8B8(&s->list, "Drift Right In Air", 0x11d);
        fn_802CE8B8(&s->list, "Turbo", 0x121);
        fn_802CF2AC(&s->list, 2);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0:
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Use Weapon", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 1:
    case 4:
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Use Weapon", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Use", 0x11a);
        fn_802CE8B8(&s->list, "Juju", 0x11c);
        fn_802CE8B8(&s->list, "Ready Jibolba", 0x121);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 2);
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 3:
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Use Weapon", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Juju", 0x11c);
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 5:
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Use Weapon", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Juju", 0x11c);
        fn_802CE8B8(&s->list, "Weapon Select", 0x11d);
        w = fn_802D2388() * 0.5f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x17:
        if (player->form != 0xc) {
            fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
            fn_802CE8B8(&s->list, "Use Weapon", 0x118);
            fn_802CE8B8(&s->list, "Jump", 0x119);
            fn_802CE8B8(&s->list, "Use", 0x11a);
            fn_802CE8B8(&s->list, "Juju", 0x11c);
            fn_802CE8B8(&s->list, "Weapon Select", 0x11d);
            w = fn_802D2388() * 0.7f;
            h = fn_802D23D4() * 0.63f;
            fn_802CF2AC(&s->list, 2);
            fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        } else {
            fn_802CE8B8(&s->list, "Throw", 0x117);
            fn_802CE8B8(&s->list, "Catch/Blue Magic", 0x118);
            fn_802CE8B8(&s->list, "Catch/Blue Magic", 0x11a);
            fn_802CE8B8(&s->list, "Move Left/Right", 0x120);
            w = fn_802D2388() * 0.5f;
            h = fn_802D23D4() * 0.63f;
            fn_802CF2AC(&s->list, 1);
            fn_802D3004(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        }
        break;
    case 7:
    case 0xc:
    case 0xd:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x16:
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Use Weapon", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Use", 0x11a);
        fn_802CE8B8(&s->list, "Juju", 0x11c);
        fn_802CE8B8(&s->list, "Weapon Select", 0x11d);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 2);
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    default:
        fn_802CE8B8(&s->list, "Throw/Ranged", 0x117);
        fn_802CE8B8(&s->list, "Use Weapon", 0x118);
        fn_802CE8B8(&s->list, "Jump", 0x119);
        fn_802CE8B8(&s->list, "Use", 0x11a);
        fn_802CE8B8(&s->list, "Juju", 0x11c);
        fn_802CE8B8(&s->list, "Weapon Select", 0x11d);
        fn_802CE8B8(&s->list, "Ready Jibolba", 0x121);
        w = fn_802D2388() * 0.7f;
        h = fn_802D23D4() * 0.63f;
        fn_802CF2AC(&s->list, 2);
        fn_802D3004(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    }
    s->SetSize(w, h);
    fn_802CF2C4(&s->list, 0x117, s->Bank(), 0x16, -1);
    fn_802CF2C4(&s->list, 0x118, s->Bank(), 0x18, -1);
    fn_802CF2C4(&s->list, 0x119, s->Bank(), 0x17, -1);
    fn_802CF2C4(&s->list, 0x11a, s->Bank(), 0x19, -1);
    fn_802CF2C4(&s->list, 0x11b, s->Bank(), 0x1b, -1);
    fn_802CF2C4(&s->list, 0x11c, s->Bank(), 0x1a, -1);
    fn_802CF2C4(&s->list, 0x11d, s->Bank(), 0x1b, -1);
    fn_802CF2C4(&s->list, 0x11e, s->Bank(), 0x1a, -1);
    fn_802CF2C4(&s->list, 0x120, s->Bank(), 0x1d, -1);
    fn_802CF2C4(&s->list, 0x121, s->Bank(), 0x1c, -1);
    fn_802CF37C(&s->list, 0x121, 1.4f, 0.8f);
    fn_802CF414(&s->list, 0x121, -10.0f, 0.0f);
    fn_802CF37C(&s->list, 0x11c, 1.4f, 0.8f);
    fn_802CF414(&s->list, 0x11c, -10.0f, 0.0f);
    fn_802CF37C(&s->list, 0x11d, 1.4f, 1.1f);
    fn_802CF37C(&s->list, 0x11e, 1.4f, 1.1f);
    fn_802CF414(&s->list, 0x11d, -10.0f, 0.0f);
    fn_802CF414(&s->list, 0x11e, -10.0f, 0.0f);
    fn_802CF2B8(&s->list, 10.0f);
    fn_802CEE34(&s->list, 4.0f, 4.0f, 4.0f, 4.0f);
    fn_802C8A1C(s->back, 0, "Back", s->Bank(), 0x18);
    fn_802D31F4(&s->frame, 0x4e20);
    s->Fade(0, 0.75f);
    s->SetActive(1);
}
