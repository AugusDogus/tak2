#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=6 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=6 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=7 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=7 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=8 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=8 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=9 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=9 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=11 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x0,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=11 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x0,0x92300064=0x1,0x92300068=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x0,0x92300068=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4 PPC_POKE=0x80404F64=0x92100000,0x92103888=0x1,0x80404EDC=0x92200000,0x922054a4=0x92300000,0x92300060=0x1,0x92300064=0x1,0x92300068=0x1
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
extern GP(Hud) lbl_80404EDC;             // front-end state
extern GP(Game) lbl_80404F64;            // game globals
int fn_8007487C(SavePanel*, int);        // value of a save slot
void fn_80049B68(Screen*, int);
void fn_802CEA2C(Box*);                  // clear
void fn_802CF558(Box*, int);
void fn_802CDFF0(Box*, const char*);     // title
void fn_802CED68(Box*, const char*);     // text
void fn_802CE8B8(Box*, const char*, int);   // add a button
void fn_802CF0E8(Box*, int);             // focus a button
const char* fn_802D6284(const char*, ...);   // format into a static buffer
void fn_802D9ED8(char*);
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_802D3130(Box*, float, float);
void fn_802D8AF8(char*, float);
}

// Memory card screen: set up the info panel text and button for card state `st`.
extern "C" void fn_80046824(Screen* w, int st) {
    int a = fn_8007487C(lbl_80404EDC->panel, lbl_80404EDC->panel->cur);
    int sum = fn_8007487C(lbl_80404EDC->panel, 0) + fn_8007487C(lbl_80404EDC->panel, 1) + fn_8007487C(lbl_80404EDC->panel, 2);
    fn_80049B68(w, st);
    switch (st) {
    case 10: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "Attention");
        fn_802CED68(&w->box, "Wrong Device in Slot A. Please insert a Memory Card.");
        if (lbl_80404F64->inGame) fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
        else fn_802CE8B8(&w->box, "Continue Without Save", 0x80000002);
        fn_802CE8B8(&w->box, "Retry", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 2: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "File Not Found");
        fn_802CED68(&w->box, "The Memory Card in Slot A does not have a Tak 2: The Staff of Dreams save game file.");
        if (lbl_80404F64->inGame) fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
        else fn_802CE8B8(&w->box, "Continue Without Loading", 0x80000002);
        fn_802CE8B8(&w->box, "Retry", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 1: {
        if (!lbl_80404F64->inGame) {
            fn_802CEA2C(&w->box);
            fn_802CF558(&w->box, 1);
            fn_802CDFF0(&w->box, "Load Game");
            fn_802CED68(&w->box, "No Memory Card found in Slot A.\nDo you wish to retry?");
            fn_802CE8B8(&w->box, "Continue Without Save", 0x80000002);
            fn_802CE8B8(&w->box, "Retry", 0x201);
            fn_802CF0E8(&w->box, 0x201);
        } else {
            fn_802CEA2C(&w->box);
            fn_802CF558(&w->box, 1);
            a = fn_8007487C(lbl_80404EDC->panel, 0);
            fn_802CED68(&w->box, fn_802D6284("No Memory Card found in Slot A.", a, sum));
            fn_802D9ED8(w->box.title);
            fn_802CDFF0(&w->box, "Problem Detected");
            float x = fn_802D2388() * 0.7f;
            float y = fn_802D23D4() * 0.61f;
            fn_802D3130(&w->box, x, y);
            fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
            fn_802CE8B8(&w->box, "Retry", 0x201);
            fn_802CF0E8(&w->box, 0x201);
        }
        break;
    }
    case 3:
    case 9: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "Format Now?");
        fn_802CED68(&w->box, "The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        w->format = 1;
        fn_802CE8B8(&w->box, "Format Memory Card", 0x202);
        fn_802CE8B8(&w->box, "Retry", 0x201);
        if (lbl_80404F64->inGame) {
            fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
            fn_802CF0E8(&w->box, 0x128);
        } else {
            fn_802CE8B8(&w->box, "Continue Without Save", 0x80000002);
            fn_802CF0E8(&w->box, 0x80000002);
        }
        break;
    }
    case 8: {
        fn_802CEA2C(&w->box);
        fn_802CED68(&w->box, fn_802D6284("No Memory Card found in Slot A.", a, sum));
        fn_802CF558(&w->box, 1);
        fn_802D9ED8(w->box.title);
        if (lbl_80404F64->inGame) fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
        else fn_802CE8B8(&w->box, "Continue Without Loading", 0x80000002);
        fn_802CE8B8(&w->box, "Retry", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 7: {
        fn_802CEA2C(&w->box);
        fn_802CF558(&w->box, 1);
        fn_802CDFF0(&w->box, "Attention");
        fn_802CED68(&w->box, "A Tak 2: The Staff of Dreams file on the Memory Card in Slot A is corrupt. This file needs to be deleted.");
        fn_802CE8B8(&w->box, "Delete File", 0x214);
        if (lbl_80404F64->inGame) fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
        else fn_802CE8B8(&w->box, "Continue Without Loading", 0x80000002);
        fn_802CE8B8(&w->box, "Try Again", 0x201);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    case 4: {
        if (lbl_80404F64->inGame) {
            fn_802CEA2C(&w->box);
            fn_802CF558(&w->box, 1);
            fn_802CE8B8(&w->box, "Retry", 0x201);
            int slots = 3;
            int n = 0;
            for (int i = 0; i < slots; i++) {
                if (lbl_80404EDC->panel->slot[i]) n++;
            }
            if (n < slots) {
                fn_802CED68(&w->box, fn_802D6284("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Existing files may be loaded and overwritten. Up to 3 files and %d blocks are needed to save 3 games.", a, sum));
                fn_802D8AF8(w->box.text, -11.0f);
                fn_802CE8B8(&w->box, "Continue", 0x16a);
            } else {
                fn_802CED68(&w->box, fn_802D6284("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Up to 3 files and %d blocks are needed to save 3 games.", a, sum));
                fn_802CE8B8(&w->box, "Continue Without Save", 0x16a);
            }
            fn_802CE8B8(&w->box, "Manage Memory Card", 0x205);
            fn_802CF0E8(&w->box, 0x201);
        }
        break;
    }
    case 6: {
        fn_802CEA2C(&w->box);
        fn_802CDFF0(&w->box, "Attention");
        fn_802CED68(&w->box, "The Memory Card in Slot A is damaged and cannot be used.");
        if (lbl_80404F64->inGame) fn_802CE8B8(&w->box, "Continue Without Save", 0x128);
        else fn_802CE8B8(&w->box, "Continue", 0x80000002);
        fn_802CE8B8(&w->box, "Retry", 0x201);
        fn_802CF558(&w->box, 1);
        fn_802CF0E8(&w->box, 0x201);
        break;
    }
    }
}
