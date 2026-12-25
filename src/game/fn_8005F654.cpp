#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Sphere__EnsureAnimSet(void*, int);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
void fn_802D3E30(void*);
void fn_802B3F94(int);
}
// Title screen: START pressed. Fade the logo out over 0.2 s, hide the text (owns its literals).
extern "C" void fn_8005F654(char* s)
{
    F(float, s, 0x14ec) = 0.2f;
    Sphere__EnsureAnimSet(s + 0x14f0, 0);
    fn_802C6DA8(F(char*, s, 0x1654) + 0x304, 0.0f, F(float, s, 0x1550));
    fn_802C6DA8(F(char*, s, 0x1654) + 0x304, F(float, s, 0x14ec) - 0.001f, F(float, s, 0x1550));
    fn_802C6DA8(F(char*, s, 0x1654) + 0x304, F(float, s, 0x14ec), 0.0f);
    UiAnimator__Restart(F(char*, s, 0x1654) + 0x304, 0);
    fn_802D3E30(s + 0x168c);
    fn_802B3F94(1);
}
