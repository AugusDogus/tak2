#include "port/types.h"
#include "game/vtab.h"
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
extern GP(Game) gWorld;
void CMenuItem_SetColor(Widget*, float, float, float, float);
void fn_802CE57C(ButtonList*);
void fn_802CED3C(ButtonList*, float, float, float);
void fn_802CED24(ButtonList*, int, int, int, int);
void fn_802CED50(ButtonList*, float);
void fn_802CEC3C(ButtonList*, float, float, float, float);
void fn_802CEC54(ButtonList*, float, float, float, float);
void fn_802CED14(ButtonList*, float, float);
void fn_802D30A8(ButtonList*, float, float);
void BaseMenu_AddItem(ButtonList*, const char*, int);
void fn_802CF2AC(ButtonList*, int);
float GetScreenWidthF(void);
float GetScreenHeightF(void);
float fn_802D4064(ButtonList*);
void CMenuItem_SetPos(ButtonList*, float, float);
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
    CMenuItem_SetColor(&s->title, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802CE57C(&s->list);
    fn_802CED3C(&s->list, 28.0f, -4.0f, 0.0f);
    fn_802CED24(&s->list, 1, 0xff, 2, 2);
    fn_802CED50(&s->list, 0.5f);
    fn_802CEC3C(&s->list, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CEC54(&s->list, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CED14(&s->list, 1.0f, 1.0f);
    fn_802D30A8(&s->list, 0.0f, 0.0f);
    Player* player = gWorld->Get(0);
    switch (gWorld->level->id) {
    case 0x28:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Turn/Pitch in Air", 0x120);
        BaseMenu_AddItem(&s->list, "Jump/Glide", 0x119);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x21:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Turn/Aim", 0x120);
        BaseMenu_AddItem(&s->list, "Shoot", 0x118);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x29:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Turn/Aim", 0x120);
        BaseMenu_AddItem(&s->list, "Launch Flea", 0x119);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 9:
    case 0x25:
        BaseMenu_AddItem(&s->list, "Launch Stone", 0x118);
        BaseMenu_AddItem(&s->list, "Brake/Back up", 0x11a);
        BaseMenu_AddItem(&s->list, "Gas", 0x119);
        BaseMenu_AddItem(&s->list, "Turn/Pitch in Air", 0x120);
        BaseMenu_AddItem(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x1c:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Turn", 0x120);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x1d:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Turn/Move", 0x120);
        BaseMenu_AddItem(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x24:
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Turn/Move", 0x120);
        BaseMenu_AddItem(&s->list, "Attack", 0x118);
        BaseMenu_AddItem(&s->list, "Grenade", 0x117);
        BaseMenu_AddItem(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x23:
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Turn/Move", 0x120);
        BaseMenu_AddItem(&s->list, "Attack", 0x118);
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x22:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Turn/Move", 0x120);
        BaseMenu_AddItem(&s->list, "Tongue Grab", 0x118);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 8:
        BaseMenu_AddItem(&s->list, "Attack", 0x118);
        // fall through
    case 2:
    case 0x26:
    case 0x27:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Duck", 0x11a);
        BaseMenu_AddItem(&s->list, "Turn/Speed Control", 0x120);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        break;
    case 0x15:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Duck", 0x11a);
        BaseMenu_AddItem(&s->list, "Turn/Speed Control", 0x120);
        BaseMenu_AddItem(&s->list, "Juju hover", 0x11c);
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x18:
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Brake", 0x117);
        BaseMenu_AddItem(&s->list, "Turn Left/Right", 0x120);
        BaseMenu_AddItem(&s->list, "Attack", 0x118);
        fn_802CF2AC(&s->list, 1);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x1e:
    case 0x20:
        BaseMenu_AddItem(&s->list, "Turn/Move", 0x120);
        BaseMenu_AddItem(&s->list, "Attack", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Mana Boost", 0x11c);
        fn_802CF2AC(&s->list, 2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0x1f:
        BaseMenu_AddItem(&s->list, "Turn/Move", 0x120);
        BaseMenu_AddItem(&s->list, "Attack", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Mana Boost", 0x11c);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x19:
    case 0x1a:
    case 0x1b:
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Grind", 0x117);
        BaseMenu_AddItem(&s->list, "Turn/Brake", 0x120);
        BaseMenu_AddItem(&s->list, "Grab", 0x118);
        BaseMenu_AddItem(&s->list, "Drift Left In Air", 0x11e);
        BaseMenu_AddItem(&s->list, "Drift Right In Air", 0x11d);
        BaseMenu_AddItem(&s->list, "Turbo", 0x121);
        fn_802CF2AC(&s->list, 2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 0:
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 1:
    case 4:
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Use", 0x11a);
        BaseMenu_AddItem(&s->list, "Juju", 0x11c);
        BaseMenu_AddItem(&s->list, "Ready Jibolba", 0x121);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 2);
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    case 3:
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Juju", 0x11c);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 5:
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Juju", 0x11c);
        BaseMenu_AddItem(&s->list, "Weapon Select", 0x11d);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 1);
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.36f + s->top);
        break;
    case 0x17:
        if (player->form != 0xc) {
            BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
            BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
            BaseMenu_AddItem(&s->list, "Jump", 0x119);
            BaseMenu_AddItem(&s->list, "Use", 0x11a);
            BaseMenu_AddItem(&s->list, "Juju", 0x11c);
            BaseMenu_AddItem(&s->list, "Weapon Select", 0x11d);
            w = GetScreenWidthF() * 0.7f;
            h = GetScreenHeightF() * 0.63f;
            fn_802CF2AC(&s->list, 2);
            CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        } else {
            BaseMenu_AddItem(&s->list, "Throw", 0x117);
            BaseMenu_AddItem(&s->list, "Catch/Blue Magic", 0x118);
            BaseMenu_AddItem(&s->list, "Catch/Blue Magic", 0x11a);
            BaseMenu_AddItem(&s->list, "Move Left/Right", 0x120);
            w = GetScreenWidthF() * 0.5f;
            h = GetScreenHeightF() * 0.63f;
            fn_802CF2AC(&s->list, 1);
            CMenuItem_SetPos(&s->list, w * 0.52f, fn_802D4064(&s->list) * 0.38f + s->top);
        }
        break;
    case 7:
    case 0xc:
    case 0xd:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x16:
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Use", 0x11a);
        BaseMenu_AddItem(&s->list, "Juju", 0x11c);
        BaseMenu_AddItem(&s->list, "Weapon Select", 0x11d);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 2);
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
        break;
    default:
        BaseMenu_AddItem(&s->list, "Throw/Ranged", 0x117);
        BaseMenu_AddItem(&s->list, "Use Weapon", 0x118);
        BaseMenu_AddItem(&s->list, "Jump", 0x119);
        BaseMenu_AddItem(&s->list, "Use", 0x11a);
        BaseMenu_AddItem(&s->list, "Juju", 0x11c);
        BaseMenu_AddItem(&s->list, "Weapon Select", 0x11d);
        BaseMenu_AddItem(&s->list, "Ready Jibolba", 0x121);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        fn_802CF2AC(&s->list, 2);
        CMenuItem_SetPos(&s->list, w * 0.5f, fn_802D4064(&s->list) * 0.6f + s->top);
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
