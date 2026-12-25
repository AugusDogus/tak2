#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Sphere__EnsureAnimSet(void*, int);
void fn_802C6DA8(void*, float, float);
void fn_802C71CC(void*, int);
void UiAnimator__Restart(void*, int);
}
// Fade the element's text out (owns its literals).
extern "C" void fn_8005FE2C(char* s)
{
    Sphere__EnsureAnimSet(s + 0x19c, 0);
    fn_802C6DA8(F(char*, s, 0x300) + 0x304, 0.0f, F(float, s, 0x1fc));
    fn_802C6DA8(F(char*, s, 0x300) + 0x304, 3.0f, 0.0f);
    fn_802C71CC(F(char*, s, 0x300) + 0x304, 1);
    UiAnimator__Restart(F(char*, s, 0x300) + 0x304, 0);
}
