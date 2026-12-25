#include "port/types.h"

struct Widget {                         // 0x19c bytes
    char pad0[0x4c];
    F32 y;                              // 0x4c
    char pad50[0x114];
    GP(char) anim;                      // 0x164, made on demand
    char pad168[0x34];
    F32 Y() const { return y; }
};
struct Hud {                            // front-end state
    char pad0[0xac];
    S32 screen;                         // 0xac
};
struct Item {                           // menu entry
    char pad0[0x19c];
    Widget label;                       // 0x19c
    char pad338[0x50];
    Widget icon;                        // 0x388
    Widget glow;                        // 0x524
};
struct Screen {
    char pad0[0x10];
    char menu[0x3480c];                 // 0x10
    Widget panel;                       // 0x3481c
    char pad349b8[0x338];
    Widget cursor;                      // 0x34cf0
};
extern "C" {
extern GP(Hud) lbl_80404EDC;
void fn_8003E5CC(Screen*);
Item* fn_8003DB30(char*);               // current entry of the menu
int fn_8003DB9C(char*, Item*);          // index of an entry
void fn_802D3EEC(Widget*, int);         // make the animation
void fn_802C7000(char*);                // clear keys
void fn_802C6DA8(char*, float, float);  // add key (time, value)
void fn_802C722C(char*, int);           // loop
void fn_802D32EC(Widget*, float, float, float, float);   // colour
void fn_802D2FB0(Widget*, int, int, int, int);           // set texture
void fn_802D3728(Widget*, int, float, float, float, float);   // corner colour
void fn_802D3EAC(Widget*);
float fn_802D2388(void);                // screen width
float fn_802D23D4(void);                // screen height
void fn_802D3004(Widget*, float, float);   // position
void fn_802D31EC(Widget*, float);
}

// Highlight the current menu entry. In a locked screen its icon gets the glow texture and dark
// corners; otherwise the icon is chosen by position and the panel cursor slides to the entry.
extern "C" void fn_80042590(Screen* s) {
    fn_8003E5CC(s);
    Item* it = fn_8003DB30(s->menu);
    if (!it) return;
    if (lbl_80404EDC->screen > 0) {
        if (!it->glow.anim) fn_802D3EEC(&it->glow, 0);
        fn_802C7000(it->glow.anim);
        fn_802C6DA8(it->glow.anim, 0.0f, 38.0f);
        fn_802C6DA8(it->glow.anim, 2.0f, 57.0f);
        fn_802C722C(it->glow.anim, 1);
        fn_802D32EC(&it->glow, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D2FB0(&it->icon, 0x12345678, 0, 1, 1);
        fn_802D32EC(&it->icon, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D3728(&it->icon, 0, 0.306f, 0.486f, 0.627f, 0.6f);
        fn_802D3728(&it->icon, 1, 0.306f, 0.486f, 0.627f, 0.6f);
        fn_802D3728(&it->icon, 2, 0.11f, 0.22f, 0.416f, 0.6f);
        fn_802D3728(&it->icon, 3, 0.11f, 0.22f, 0.416f, 0.6f);
        fn_802D32EC(&it->label, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D3EAC(&it->label);
        return;
    }
    switch (fn_8003DB9C(s->menu, it)) {
    case 0:
    default:
        fn_802D2FB0(&it->icon, 8, 0, 1, 1);
        if (!s->panel.anim) fn_802D3EEC(&s->panel, 0);
        fn_802C7000(s->panel.anim + 0x214);
        if (s->cursor.y < 168.0f) fn_802C6DA8(s->panel.anim + 0x214, 0.0f, 66.0f);
        else fn_802C6DA8(s->panel.anim + 0x214, 0.0f, -95.0f);
        fn_802C6DA8(s->panel.anim + 0x214, 0.5f, -2.0f);
        fn_802C722C(s->panel.anim + 0x214, 0);
        fn_802D3004(&s->cursor, fn_802D2388() * 0.5f + 6.0f, fn_802D23D4() * 0.5f - 30.0f);
        fn_802D31EC(&s->cursor, 0.0f);
        break;
    case 1:
        fn_802D2FB0(&it->icon, 8, 0, 1, 1);
        if (!s->panel.anim) fn_802D3EEC(&s->panel, 0);
        fn_802C7000(s->panel.anim + 0x214);
        fn_802C6DA8(s->panel.anim + 0x214, 0.0f, s->cursor.Y());
        fn_802C6DA8(s->panel.anim + 0x214, 0.5f, 66.0f);
        fn_802C722C(s->panel.anim + 0x214, 0);
        fn_802D31EC(&s->cursor, 75.0f);
        fn_802D3004(&s->cursor, fn_802D2388() * 0.5f + 8.0f, fn_802D23D4() * 0.5f - 25.0f);
        break;
    case 2:
        fn_802D2FB0(&it->icon, 6, 0, 1, 1);
        if (!s->panel.anim) fn_802D3EEC(&s->panel, 0);
        fn_802C7000(s->panel.anim + 0x214);
        fn_802C6DA8(s->panel.anim + 0x214, 0.0f, s->cursor.Y());
        fn_802C6DA8(s->panel.anim + 0x214, 0.5f, 157.0f);
        fn_802C722C(s->panel.anim + 0x214, 0);
        fn_802D31EC(&s->cursor, 167.0f);
        fn_802D3004(&s->cursor, fn_802D2388() * 0.5f + 14.0f, fn_802D23D4() * 0.5f - 12.0f);
        break;
    case 3:
        fn_802D2FB0(&it->icon, 4, 0, 1, 1);
        if (!s->panel.anim) fn_802D3EEC(&s->panel, 0);
        fn_802C7000(s->panel.anim + 0x214);
        fn_802C6DA8(s->panel.anim + 0x214, 0.0f, s->cursor.Y());
        fn_802C6DA8(s->panel.anim + 0x214, 0.5f, 212.0f);
        fn_802C722C(s->panel.anim + 0x214, 0);
        fn_802D31EC(&s->cursor, 222.0f);
        fn_802D3004(&s->cursor, fn_802D2388() * 0.5f + 6.0f, fn_802D23D4() * 0.5f - 22.0f);
        break;
    case 4:
        fn_802D2FB0(&it->icon, 6, 0, 1, 1);
        if (!s->panel.anim) fn_802D3EEC(&s->panel, 0);
        fn_802C7000(s->panel.anim + 0x214);
        if (s->cursor.y < 168.0f) fn_802C6DA8(s->panel.anim + 0x214, 0.0f, 358.0f);
        else fn_802C6DA8(s->panel.anim + 0x214, 0.0f, 212.0f);
        fn_802C6DA8(s->panel.anim + 0x214, 0.5f, 265.0f);
        fn_802C722C(s->panel.anim + 0x214, 0);
        fn_802D31EC(&s->cursor, 272.0f);
        fn_802D3004(&s->cursor, fn_802D2388() * 0.5f - 6.0f, fn_802D23D4() * 0.5f - 24.0f);
        break;
    }
    fn_802D32EC(&it->label, 1.0f, 1.0f, 1.0f, 1.0f);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=0 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0x41bd2d4e,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0x3f09186b,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=2 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0x41f78b5c,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=3 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0x4236e29e,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=4 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0xc179abbc,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=5 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0xc1a57517,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=-1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0x43960000,0x92034d88=0xc1a87d58,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=0 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0x40a00000,0x92034d88=0x4205a4e8,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=4 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x92500000,0x92034d3c=0x43960000,0x92034d88=0x422ea96e,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=0 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0xc1b80aaf,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1,0x92034980=0x92500000,0x92034d3c=0xc0a00000,0x92034d88=0x41f40961,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0,fn_8003DB9C=2 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x0,0x92034d3c=0x43960000,0x92034d88=0xc19441f8,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=3 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0x41c3fdbe,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=4 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x92500000,0x92034d3c=0xc0a00000,0x92034d88=0xc210aad4,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=5 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0x41e9a9db,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=-1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1,0x92034980=0x0,0x92034d3c=0x40a00000,0x92034d88=0xc04c7b10,0x92100688=0x92600000
