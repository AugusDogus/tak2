#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;               // front-end state (+0x54a4: save slot table)
extern int lbl_80404E94;
extern char* gEngine;
extern float lbl_8034DDF4[], lbl_8034DDF8[], lbl_8034DDFC[], lbl_8034DE00[], lbl_8034DE04[], lbl_8034DE08[], lbl_8034DE0C[];
float GetScreenWidthF(void);
float GetScreenHeightF(void);
void fn_802D3130(char*, float, float);
void fn_802D8B10(char*, float);
extern char lbl_8034D10C[], lbl_8034D4AC[], lbl_8034D4E4[], lbl_8034D7D8[], lbl_8034D8A8[], lbl_8034D4FC[], lbl_8034D504[], lbl_8034D514[],
    lbl_8034D5C0[], lbl_8034D5F4[], lbl_8034D600[], lbl_8034D65C[], lbl_8034D670[], lbl_8034D29C[],
    lbl_8034D6E8[], lbl_8034D7E4[], lbl_8034D8BC[], lbl_8034DE10[];
int fn_8007487C(char*, int);
int SaveGame__ScanStorageSlots(char*);
void fn_802CEA2C(char*);
void fn_802CF558(char*, int);
void fn_802CDFF0(char*, char*);
void BaseMenu_SetMessage(char*, char*);
void BaseMenu_AddItem(char*, char*, int);
void fn_802CF0E8(char*, int);
char* CMenuItem_Printf(const char*, ...);
void fn_802D9ED8(char*);
void fn_802D8AF8(char*, float);
}

#define W (p + 0x10000 - 0x370c)
#define SLOTS() F(char*, gGame, 0x54a4)
#define FLAG F(int, gWorld, 0x3888)

// Memory card screen: error/info panel for card state `st` (variant of fn_80049B68 that also
// positions the panel and the busy sprite first).
extern "C" void fn_8004952C(char* p, int st) {
    int n = 0;
    int a = fn_8007487C(SLOTS(), F(int, SLOTS(), 0x48));
    int s0 = fn_8007487C(SLOTS(), 0);
    int s1 = fn_8007487C(SLOTS(), 1);
    int sum = s0 + s1 + fn_8007487C(SLOTS(), 2);
    F(int, gEngine, 8) = n;
    lbl_80404E94 = n;
    fn_802D3130(W, GetScreenWidthF() * lbl_8034DDF4[0], GetScreenHeightF() * lbl_8034DDF8[0]);
    fn_802D8B10(p + 0x10000 + 0x2574, GetScreenWidthF() * lbl_8034DDFC[0]);
    switch (st) {
    case 1:
        fn_802CEA2C(W);
        fn_802D3130(W, GetScreenWidthF() * lbl_8034DE00[0], GetScreenHeightF() * lbl_8034DE04[0]);
        fn_802D8B10(p + 0x10000 + 0x2574, GetScreenWidthF() * lbl_8034DE08[0]);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x100);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        fn_802CF0E8(W, 0x201);
        fn_802CF558(W, 1);
        a = fn_8007487C(SLOTS(), 0);
        BaseMenu_SetMessage(W, CMenuItem_Printf(lbl_8034D5C0, a, sum));
        fn_802D9ED8(p + 0x10000 - 0x356c);
        F(int, gGame, 0xe0) = n;
        break;
    case 10:
        fn_802CEA2C(W);
        fn_802CF558(W, 1);
        fn_802CDFF0(W, lbl_8034D10C);
        BaseMenu_SetMessage(W, lbl_8034D4AC);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x80000002);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        fn_802CF0E8(W, 0x201);
        break;
    case 3:
        fn_802CEA2C(W);
        fn_802CF558(W, 1);
        fn_802CDFF0(W, lbl_8034D5F4);
        BaseMenu_SetMessage(W, lbl_8034D600);
        F(int, p + 0x40000, 0x6648) = n;
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        BaseMenu_AddItem(W, lbl_8034D65C, 0x202);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x100);
        fn_802CF0E8(W, 0x100);
        break;
    case 4: {
        fn_802CEA2C(W);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        SaveGame__ScanStorageSlots(SLOTS());
        for (int i = 0; i < 3; i++)
            if (F(int, SLOTS() + 0x60, i * 4) != 0) n++;
        if (n < 3) {
            BaseMenu_SetMessage(W, CMenuItem_Printf(lbl_8034D6E8, a, sum));
            fn_802D8AF8(p + 0x10000 + 0x2574, lbl_8034DE0C[0]);
            BaseMenu_AddItem(W, lbl_8034D7D8, 0x100);
        } else {
            BaseMenu_SetMessage(W, CMenuItem_Printf(lbl_8034D7E4, a, sum));
            BaseMenu_AddItem(W, lbl_8034D4E4, 0x100);
        }
        BaseMenu_AddItem(W, lbl_8034D8A8, 0x205);
        fn_802CF558(W, 1);
        fn_802CF0E8(W, 0x201);
        fn_802D9ED8(p + 0x10000 - 0x356c);
        break;
    }
    case 8:
        fn_802CEA2C(W);
        BaseMenu_SetMessage(W, CMenuItem_Printf(lbl_8034D5C0, a, sum));
        fn_802D9ED8(p + 0x10000 - 0x356c);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x100);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        fn_802CF558(W, 1);
        fn_802CF0E8(W, 0x201);
        break;
    case 9:
        fn_802CEA2C(W);
        BaseMenu_SetMessage(W, lbl_8034D600);
        F(int, p + 0x40000, 0x6648) = n;
        BaseMenu_AddItem(W, lbl_8034D65C, 0x202);
        fn_802CF558(W, 1);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x80000002);
        fn_802CF0E8(W, 0x80000002);
        break;
    default:
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x100);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        fn_802CF558(W, 1);
        fn_802D9ED8(p + 0x10000 - 0x356c);
        BaseMenu_SetMessage(W, CMenuItem_Printf(lbl_8034D5C0, a, sum));
        break;
    case 6:
        fn_802CEA2C(W);
        fn_802CDFF0(W, lbl_8034D10C);
        BaseMenu_SetMessage(W, lbl_8034D8BC);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x100);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        fn_802CF558(W, 1);
        fn_802CF0E8(W, 0x201);
        break;
    case 7:
        fn_802CEA2C(W);
        fn_802CF558(W, 1);
        fn_802CDFF0(W, lbl_8034D10C);
        BaseMenu_SetMessage(W, lbl_8034D670);
        BaseMenu_AddItem(W, lbl_8034D29C, 0x214);
        BaseMenu_AddItem(W, lbl_8034D4E4, 0x80000002);
        BaseMenu_AddItem(W, lbl_8034D4FC, 0x201);
        fn_802CF0E8(W, 0x201);
        break;
    }
}
