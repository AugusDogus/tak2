#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;              // HUD
void fn_8003E5D0(char*);                // deselect animation
char* fn_8003DB4C(char*);               // previous item
int fn_8003DB9C(char*, char*);          // item index
void fn_802D2FB0(void*, int, int, int, int);   // set texture
void fn_802D1DAC(void*);
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void fn_802D3EB8(void*);
void Sphere__SetCornerColor(void*, int, float, float, float, float);   // corner colour
}

// Restore the look of the previously selected item: its normal icon (by position) and white
// corners, or, while the HUD is in a locked mode, a hidden icon and a dimmed lock icon.
extern "C" void fn_80042C10(char* s) {
    char* m = s + 0x10;
    fn_8003E5D0(s);
    char* it = fn_8003DB4C(m);
    if (!it) return;
    if (F(int, gGame, 0xac) > 0) {
        char* icon = it + 0x388;
        fn_802D2FB0(icon, 0x12345678, 0, 1, 1);
        char* lock = it + 0x524;
        fn_802D1DAC(F(void*, it, 0x688));
        CMenuItem_SetColor(icon, 0.0f, 0.0f, 0.0f, 0.0f);
        CMenuItem_SetColor(lock, 1.0f, 1.0f, 1.0f, 0.3f);
        fn_802D2FB0(lock, 0x26, 0, 1, 1);
        CMenuItem_SetColor(it + 0x19c, 0.643f, 0.651f, 0.929f, 1.0f);
        fn_802D3EB8(it + 0x19c);
        return;
    }
    switch (fn_8003DB9C(m, it)) {
    case 0:
    default:
        fn_802D2FB0(it + 0x388, 7, 0, 1, 1);
        break;
    case 1:
        fn_802D2FB0(it + 0x388, 7, 0, 1, 1);
        break;
    case 2:
        fn_802D2FB0(it + 0x388, 5, 0, 1, 1);
        break;
    case 3:
        fn_802D2FB0(it + 0x388, 3, 0, 1, 1);
        break;
    case 4:
        fn_802D2FB0(it + 0x388, 5, 0, 1, 1);
        break;
    }
    char* t = it + 0x19c;
    CMenuItem_SetColor(t, 0.643f, 0.651f, 0.929f, 1.0f);
    Sphere__SetCornerColor(t, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    Sphere__SetCornerColor(t, 1, 1.0f, 1.0f, 1.0f, 1.0f);
    Sphere__SetCornerColor(t, 2, 1.0f, 1.0f, 1.0f, 1.0f);
    Sphere__SetCornerColor(t, 3, 1.0f, 1.0f, 1.0f, 1.0f);
}
