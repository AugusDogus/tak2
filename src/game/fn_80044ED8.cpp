#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;              // HUD
extern char lbl_8034CC00[];             // "shell\\gadgets.dbl"
extern char lbl_8034CC14[];             // "Move"
extern char lbl_8034CC1C[];             // "Select"
extern char lbl_8034CC24[];             // "Cancel"
extern char lbl_8034D29C[];             // "Delete File"
extern char lbl_8034D2A8[];             // "Do you really want to delete Game %d?"
extern char lbl_8034D10C[];             // "Attention"
extern char lbl_8034D118[];             // "Yes"
extern char lbl_8034D11C[];             // "No"
void* dblLoad(const char*, int, int);   // find resource
void fn_802D24E4(void*, void*, int, int, int, int);
void fn_802D31A8(void*, float, float);
void fn_802CDFF0(void*, const char*);   // dialog title
void fn_802CF558(void*, int);
const char* CMenuItem_Printf(const char*, ...);   // format into a static buffer
void BaseMenu_SetMessage(void*, const char*);   // dialog text
float GetScreenWidthF(void);                // screen width
void fn_802D8B10(void*, float);
void fn_802CEDB0(void*, float, float, float);
void fn_802CEE10(void*, int, int, int, int);
void fn_802CED8C(void*, float, float, float, float);
void fn_802CE024(void*, float, float, float, float);
void fn_802CE048(void*, float, float, float);
void fn_802CE0A8(void*, int, int, int, int);
void fn_802CED3C(void*, float, float, float);
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void BaseMenu_AddItem(void*, const char*, int);   // add button
void fn_802CF0E8(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_802CD864(void*, int);
void fn_802CEAD4(void*, int);
void fn_802CF0D8(void*, void (*)(void), void*);   // result callback
void fn_800463DC(void);
void fn_802CEE34(void*, float, float, float, float);
void fn_802D31F4(void*, int);
void fn_802C8A1C(void*, int, const char*, void*, int);   // button hint
void fn_802C8BDC(void*, float, float, float);
}

// Build the "Delete File" confirmation dialog (+0x3b7b0) for the selected game slot.
extern "C" void fn_80044ED8(char* p) {
    void* res = dblLoad(lbl_8034CC00, 0, 0);
    char* dlg = p + 0x3b7b0;
    fn_802D24E4(dlg, res, 9, 0, 1, 1);
    fn_802D31A8(dlg, 80.0f, 48.0f);
    fn_802CDFF0(dlg, lbl_8034D29C);
    fn_802CF558(dlg, 1);
    BaseMenu_SetMessage(dlg, CMenuItem_Printf(lbl_8034D2A8, F(int, F(char*, gGame, 0x54a4), 0x48) + 1));
    fn_802D8B10(p + 0x41430, GetScreenWidthF() * 0.6f);
    fn_802CEDB0(dlg, 32.0f, -4.0f, 0.5f);
    fn_802CEE10(dlg, 1, 0xff, 2, 2);
    fn_802CED8C(dlg, 1.0f, 0.75f, 0.3f, 1.0f);
    fn_802CDFF0(dlg, lbl_8034D10C);
    fn_802CE024(dlg, 0.82f, 0.48f, 0.14f, 1.0f);
    fn_802CE048(dlg, 48.0f, -4.0f, 0.5f);
    fn_802CE0A8(dlg, 1, 0xff, 2, 2);
    fn_802CED3C(dlg, 42.0f, -4.0f, 0.0f);
    CMenuItem_SetColor(dlg, 0.0f, 0.0f, 0.0f, 0.0f);
    BaseMenu_AddItem(dlg, lbl_8034D118, 0x206);
    BaseMenu_AddItem(dlg, lbl_8034D11C, 0x204);
    fn_802CF0E8(dlg, 0x204);
    fn_802CDA1C(dlg, 0.75f, 0);
    fn_802CD864(dlg, 1);
    fn_802CEAD4(dlg, 0x204);
    fn_802CF0D8(dlg, fn_800463DC, p);
    fn_802CEE34(dlg, 8.0f, 8.0f, 0.0f, 48.0f);
    fn_802D31F4(dlg, 0xf000);
    char* hints = p + 0x4161c;
    fn_802C8A1C(hints, 0, lbl_8034CC14, res, 0x12);
    fn_802C8A1C(hints, 1, lbl_8034CC1C, res, 0x17);
    fn_802C8A1C(hints, 2, lbl_8034CC24, res, 0x18);
    fn_802C8BDC(hints, 32.0f, -4.0f, 0.0f);
}
