#include "port/types.h"
#include "game/vtab.h"
struct Text { char d[0x1ec]; };         // text layer
struct Screen {
    char pad[0x8];
    VS8(a) VS8(b) VS8(c) VS8(d) VS1(e)
    virtual void Moved();               // vtable +0x110
};
#define LIST(s) ((char*)(s) + 0x10)     // the item list of a screen
struct Widget {
    char p0[0x19c];
    Text label;                         // +0x19c
    Text value;                         // +0x388
};
struct Option { GP(const char) name; S32 id; };
struct Mode { char p0[0x20]; S32 type; };
struct Globals { char p0[0x3a0]; GP(Mode) mode; };
struct Hud {
    char p0[0xac];
    S32 screen;                         // +0xac
    S32 pb0;
    S32 allUnlocked;                    // +0xb4
    char pb8[0x15c - 0xb8];
    char unlocks[1];                    // +0x15c
};
struct Selection { S32 p0[4]; S32 item[3]; };   // per-item selection counters
extern "C" {
// gptr=gGame retmod=fn_8003DB9C:5
extern GP(Hud) gGame;            // front-end state
extern GP(Globals) gWorld;        // game globals
extern Selection lbl_803C64B4;
extern Option lbl_80390F8C[], lbl_80391094[], lbl_803910CC[];
Widget* fn_8003DB30(char*);             // current widget
int fn_8003DB9C(char*, Widget*);        // index of a widget
Widget* fn_8003DC0C(char*, int);        // widget of item n
void fn_8003D960(char*);
void fn_8003D9F8(char*);
void fn_8003D954(char*);
void fn_8003D950(char*);
void fn_8003DA90(char*);
void fn_8003DAA8(char*);
void fn_8003DA9C(char*);
int Sfx_Play2D(const char*, float, int, float);   // play a sound
int CPersistentData_GetInt(char*, const char*);    // is the name in the set
void CTextItem_SetText(Text*, const char*);   // set text
float fn_802D84D0(Text*);
float fn_802D4064(Text*);
void CMenuItem_SetPos(Text*, float, float);
}

// Main menu "left": first the generic move (screen 0), then the three cycling items: locked items only
// play the error sound, otherwise the counter steps back (wrapping from -1 to the end) and the item text is rebuilt.
extern "C" void fn_80041020(Screen* s) {
    Widget* sel = fn_8003DB30(LIST(s));
    if (gGame->screen == 0) {
        int moved = 0;
        switch (fn_8003DB9C(LIST(s), sel)) {
        case 0:
            moved = 1;
            fn_8003DA90(LIST(s));
            fn_8003DAA8(LIST(s));
            break;
        case 1:
            moved = 1;
            fn_8003D9F8(LIST(s));
            break;
        case 2:
        case 3:
            moved = 1;
            fn_8003D960(LIST(s));
            break;
        case 4:
            moved = 1;
            fn_8003DA90(LIST(s));
            fn_8003DA9C(LIST(s));
            break;
        }
        if (moved) {
            Sfx_Play2D("menu_up", 1.0f, 0, 0.0f);
            s->Moved();
        }
    }
    Widget* cur = fn_8003DB30(LIST(s));
    if (cur == fn_8003DC0C(LIST(s), 2) && gGame->screen == 0xd) {
        if (!CPersistentData_GetInt(gGame->unlocks, "XMenu_Music") && !gGame->allUnlocked) {
            Sfx_Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (gWorld->mode->type != 1 && gWorld->mode->type != 7) Sfx_Play2D("menu_left", 1.0f, 0, 0.0f);
            lbl_803C64B4.item[0]--;
            if (lbl_803C64B4.item[0] < -1) lbl_803C64B4.item[0] = 0x20;
            fn_8003D950(LIST(s));
            if (cur) {
                Text* t;
                if (lbl_803C64B4.item[0] == -1) {
                    t = &cur->label;
                    CTextItem_SetText(t, "Tak 2 Music");
                } else {
                    CTextItem_SetText(&cur->label, lbl_80390F8C[lbl_803C64B4.item[0]].name);
                    t = &cur->label;
                }
                float x = fn_802D84D0(t) * -0.5f;
                CMenuItem_SetPos(t, x, fn_802D4064(&cur->value) * 0.34f);
            }
            s->Moved();
        }
    }
    if (cur == fn_8003DC0C(LIST(s), 3) && gGame->screen == 0xd) {
        if (!CPersistentData_GetInt(gGame->unlocks, "XMenu_SFX1") && !gGame->allUnlocked) {
            Sfx_Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (gWorld->mode->type != 1 && gWorld->mode->type != 7) Sfx_Play2D("menu_left", 1.0f, 0, 0.0f);
            lbl_803C64B4.item[1]--;
            if (lbl_803C64B4.item[1] < -1) lbl_803C64B4.item[1] = 0x6;
            fn_8003D950(LIST(s));
            if (cur) {
                Text* t;
                if (lbl_803C64B4.item[1] == -1) {
                    t = &cur->label;
                    CTextItem_SetText(t, "Tak 2 Sound Effects 1");
                } else {
                    CTextItem_SetText(&cur->label, lbl_80391094[lbl_803C64B4.item[1]].name);
                    t = &cur->label;
                }
                float x = fn_802D84D0(t) * -0.5f;
                CMenuItem_SetPos(t, x, fn_802D4064(&cur->value) * 0.34f);
            }
            s->Moved();
        }
    }
    if (cur == fn_8003DC0C(LIST(s), 4) && gGame->screen == 0xd) {
        if (!CPersistentData_GetInt(gGame->unlocks, "XMenu_SFX2") && !gGame->allUnlocked) {
            Sfx_Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (gWorld->mode->type != 1 && gWorld->mode->type != 7) Sfx_Play2D("menu_left", 1.0f, 0, 0.0f);
            lbl_803C64B4.item[2]--;
            if (lbl_803C64B4.item[2] < -1) lbl_803C64B4.item[2] = 0x5;
            fn_8003D950(LIST(s));
            if (cur) {
                Text* t;
                if (lbl_803C64B4.item[2] == -1) {
                    t = &cur->label;
                    CTextItem_SetText(t, "Tak 2 Sound Effects 2");
                } else {
                    CTextItem_SetText(&cur->label, lbl_803910CC[lbl_803C64B4.item[2]].name);
                    t = &cur->label;
                }
                float x = fn_802D84D0(t) * -0.5f;
                CMenuItem_SetPos(t, x, fn_802D4064(&cur->value) * 0.34f);
            }
            s->Moved();
        }
    }
}
