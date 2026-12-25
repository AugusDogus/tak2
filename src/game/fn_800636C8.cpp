#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803515BC[];
float GetScreenWidthF();
float GetScreenHeightF();
void fn_802D3130(void*, float, float);
void fn_802D8B10(void*, float);
void CTextItem_SetText(void*, const char*);
void fn_802D8A88(void*, float);
void fn_80064074(char*, int);
void fn_802D3DB4(void*);
void fn_80062AE8(char*);
void fn_80063FCC(char*, const char*, int);
}
// Inventory page, back pressed: finish a pending layout and refresh, or leave the counting mode
// (owns its literals).
extern "C" void fn_800636C8(char* p)
{
    if (F(int, p, 0x3e7c)) {
        if (F(int, p, 0x3e80)) {
            F(int, p, 0x3e80) = 0;
            char* panel = p + 0x3e88;
            char* bar = p + 0x4024;
            char* title = p + 0x2754;
            float w = GetScreenWidthF() * 0.5f;
            fn_802D3130(panel, w, GetScreenHeightF() * 0.25f);
            fn_802D8B10(bar, GetScreenWidthF() * 0.46f);
            CTextItem_SetText(title, lbl_803515BC);
            fn_802D8A88(title, 40.0f);
        }
        fn_80064074(p, 1);
    } else if (F(int, p, 0x1b4)) {
        F(int, p, 0x1b4) = 0;
        fn_802D3DB4(p + 0x32e8);
        fn_802D3DB4(p + 0x1cbc);
        fn_80062AE8(p);
    }
}
