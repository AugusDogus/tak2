#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
void fn_802D6DF4(void*);
void CTextItem_SetText(void*, const char*);
float GetScreenWidthF();
float GetScreenHeightF();
void CMenuItem_SetPos(void*, float, float);
void fn_802D89C8(void*, float, float, float, float, float);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3EAC(void*);
void Sphere__EnsureAnimSet(void*, int);
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
}

// In mode 7: show the "Bonus Feature Unlocked" message and start its fade (owns its literal pool).
extern "C" void fn_8005B08C(char* s)
{
    if (F(int, F(char*, gWorld, 0x3a0), 0x20) != 7) return;
    char* t = s + 0x6d310;
    fn_802D6DF4(t);
    CTextItem_SetText(t, "Bonus Feature Unlocked");
    float w = GetScreenWidthF() * 0.5f;
    CMenuItem_SetPos(t, w, GetScreenHeightF() * 0.9f);
    fn_802D89C8(t, 20.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    CMenuItem_SetSize(t, 0.5f, 0.5f);
    fn_802D3EAC(t);
    Sphere__EnsureAnimSet(t, 0);
    fn_802C71CC(F(char*, s, 0x6d474) + 0x304, 1);
    fn_802C6DA8(F(char*, s, 0x6d474) + 0x304, 0.0f, 1.0f);
    fn_802C6DA8(F(char*, s, 0x6d474) + 0x304, 2.0f, 1.0f);
    fn_802C6DA8(F(char*, s, 0x6d474) + 0x304, 5.0f, 0.0f);
    UiAnimator__Restart(F(char*, s, 0x6d474) + 0x304, 0);
}
