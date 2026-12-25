#include "port/types.h"
struct SavePanel { char pad[0x48]; S32 cur; char pad2[0x14]; S32 slot[3]; };
struct Hud { char pad[0x54a4]; GP(SavePanel) panel; };
struct Game { char pad[0x3888]; S32 inGame; };
struct Box {
    char d[0x1a0];
    char title[0x5ae0];                 // +0x1a0
    char text[0x4e8c];                  // +0x5c80
};
struct Screen {
    char pad[0xc8f4];
    Box box;                            // +0xc8f4
    char pad2[0x46648 - 0x17400];
    S32 format;                         // +0x46648
};
extern "C" {
extern GP(Hud) gGame;             // front-end state
extern GP(Game) gWorld;            // game globals
int fn_8007487C(SavePanel*, int);        // value of a save slot
void fn_80049B68(Screen*, int);
void fn_802CEA2C(Box*);                  // clear
void fn_802CF558(Box*, int);
void fn_802CDFF0(Box*, const char*);     // title
void BaseMenu_SetMessage(Box*, const char*);     // text
void BaseMenu_AddItem(Box*, const char*, int);   // add a button
void fn_802CF0E8(Box*, int);             // focus a button
const char* CMenuItem_Printf(const char*, ...);   // format into a static buffer
void fn_802D9ED8(char*);
float GetScreenWidthF(void);                 // screen width
float GetScreenHeightF(void);                 // screen height
void fn_802D3130(Box*, float, float);
void fn_802D8AF8(char*, float);
}

// Memory card screen: set up the info panel text and button for card state `st`.
extern "C" void fn_80046824(Screen* w, int st) {
    int a = fn_8007487C(gGame->panel, gGame->panel->cur);
    int sum = fn_8007487C(gGame->panel, 0) + fn_8007487C(gGame->panel, 1) + fn_8007487C(gGame->panel, 2);
    fn_80049B68(w, st);
    switch (st) {
    case 10: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "Attention");
        BaseMenu_SetMessage(&w->box, "Wrong Device in Slot A. Please insert a Memory Card.");
        if (gWorld->inGame) BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
        else BaseMenu_AddItem(&w->box, "Continue Without Save", 0x80000002);
        BaseMenu_AddItem(&w->box, "Retry", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 2: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "File Not Found");
        BaseMenu_SetMessage(&w->box, "The Memory Card in Slot A does not have a Tak 2: The Staff of Dreams save game file.");
        if (gWorld->inGame) BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
        else BaseMenu_AddItem(&w->box, "Continue Without Loading", 0x80000002);
        BaseMenu_AddItem(&w->box, "Retry", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 1: {
        if (!gWorld->inGame) {
            fn_802CEA2C(&w->box);
            fn_802CF558(&w->box, 1);
            fn_802CDFF0(&w->box, "Load Game");
            BaseMenu_SetMessage(&w->box, "No Memory Card found in Slot A.\nDo you wish to retry?");
            BaseMenu_AddItem(&w->box, "Continue Without Save", 0x80000002);
            BaseMenu_AddItem(&w->box, "Retry", 0x201);
            fn_802CF0E8(&w->box, 0x201);
        } else {
            fn_802CEA2C(&w->box);
            fn_802CF558(&w->box, 1);
            a = fn_8007487C(gGame->panel, 0);
            BaseMenu_SetMessage(&w->box, CMenuItem_Printf("No Memory Card found in Slot A.", a, sum));
            fn_802D9ED8(w->box.title);
            fn_802CDFF0(&w->box, "Problem Detected");
            float x = GetScreenWidthF() * 0.7f;
            float y = GetScreenHeightF() * 0.61f;
            fn_802D3130(&w->box, x, y);
            BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
            BaseMenu_AddItem(&w->box, "Retry", 0x201);
            fn_802CF0E8(&w->box, 0x201);
        }
        break;
    }
    case 3:
    case 9: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "Format Now?");
        BaseMenu_SetMessage(&w->box, "The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        w->format = 1;
        BaseMenu_AddItem(&w->box, "Format Memory Card", 0x202);
        BaseMenu_AddItem(&w->box, "Retry", 0x201);
        if (gWorld->inGame) {
            BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
            fn_802CF0E8(&w->box, 0x128);
        } else {
            BaseMenu_AddItem(&w->box, "Continue Without Save", 0x80000002);
            fn_802CF0E8(&w->box, 0x80000002);
        }
        break;
    }
    case 8: {
        fn_802CEA2C(&w->box);
        BaseMenu_SetMessage(&w->box, CMenuItem_Printf("No Memory Card found in Slot A.", a, sum));
        fn_802CF558(&w->box, 1);
        fn_802D9ED8(w->box.title);
        if (gWorld->inGame) BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
        else BaseMenu_AddItem(&w->box, "Continue Without Loading", 0x80000002);
        BaseMenu_AddItem(&w->box, "Retry", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 7: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "Attention");
        BaseMenu_SetMessage(&w->box, "A Tak 2: The Staff of Dreams file on the Memory Card in Slot A is corrupt. This file needs to be deleted.");
        BaseMenu_AddItem(&w->box, "Delete File", 0x214);
        if (gWorld->inGame) BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
        else BaseMenu_AddItem(&w->box, "Continue Without Loading", 0x80000002);
        BaseMenu_AddItem(&w->box, "Try Again", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 4: {
        if (gWorld->inGame) {
            fn_802CEA2C(&w->box);
            fn_802CF558(&w->box, 1);
            BaseMenu_AddItem(&w->box, "Retry", 0x201);
            int slots = 3;
            int n = 0;
            for (int i = 0; i < slots; i++) {
                if (gGame->panel->slot[i]) n++;
            }
            if (n < slots) {
                BaseMenu_SetMessage(&w->box, CMenuItem_Printf("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Existing files may be loaded and overwritten. Up to 3 files and %d blocks are needed to save 3 games.", a, sum));
                fn_802D8AF8(w->box.text, -11.0f);
                BaseMenu_AddItem(&w->box, "Continue", 0x16a);
            } else {
                BaseMenu_SetMessage(&w->box, CMenuItem_Printf("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Up to 3 files and %d blocks are needed to save 3 games.", a, sum));
                BaseMenu_AddItem(&w->box, "Continue Without Save", 0x16a);
            }
            BaseMenu_AddItem(&w->box, "Manage Memory Card", 0x205);
            fn_802CF0E8(&w->box, 0x201);
        }
        break;
    }
    case 6: {
        fn_802CEA2C(&w->box);
        fn_802CDFF0(&w->box, "Attention");
        BaseMenu_SetMessage(&w->box, "The Memory Card in Slot A is damaged and cannot be used.");
        if (gWorld->inGame) BaseMenu_AddItem(&w->box, "Continue Without Save", 0x128);
        else BaseMenu_AddItem(&w->box, "Continue", 0x80000002);
        BaseMenu_AddItem(&w->box, "Retry", 0x201);
        fn_802CF558(&w->box, 1);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    }
}
