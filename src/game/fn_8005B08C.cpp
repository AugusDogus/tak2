#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
void fn_802D6DF4(void*);
void fn_802D7018(void*, const char*);
float fn_802D2388();
float fn_802D23D4();
void fn_802D3004(void*, float, float);
void fn_802D89C8(void*, float, float, float, float, float);
void fn_802D309C(void*, float, float);
void fn_802D3EAC(void*);
void fn_802D3EEC(void*, int);
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);
void fn_802C722C(void*, int);
}

// In mode 7: show the "Bonus Feature Unlocked" message and start its fade (owns its literal pool).
extern "C" void fn_8005B08C(char* s)
{
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 0x20) != 7) return;
    char* t = s + 0x6d310;
    fn_802D6DF4(t);
    fn_802D7018(t, "Bonus Feature Unlocked");
    float w = fn_802D2388() * 0.5f;
    fn_802D3004(t, w, fn_802D23D4() * 0.9f);
    fn_802D89C8(t, 20.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    fn_802D309C(t, 0.5f, 0.5f);
    fn_802D3EAC(t);
    fn_802D3EEC(t, 0);
    fn_802C71CC(F(char*, s, 0x6d474) + 0x304, 1);
    fn_802C6DA8(F(char*, s, 0x6d474) + 0x304, 0.0f, 1.0f);
    fn_802C6DA8(F(char*, s, 0x6d474) + 0x304, 2.0f, 1.0f);
    fn_802C6DA8(F(char*, s, 0x6d474) + 0x304, 5.0f, 0.0f);
    fn_802C722C(F(char*, s, 0x6d474) + 0x304, 0);
}
