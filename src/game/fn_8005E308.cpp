#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Sphere__EnsureAnimSet(void*, int);
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
}
static inline void Ramp(char* s, int track, int from, float t, float to) {
    fn_802C71CC(F(char*, s, 0x310) + track, 1);
    fn_802C6DA8(F(char*, s, 0x310) + track, 0.0f, F(float, s, from));
    fn_802C6DA8(F(char*, s, 0x310) + track, t, to);
    UiAnimator__Restart(F(char*, s, 0x310) + track, 0);
}
// Animate the four colour channels from their current values to (r, g, b, a) over time t
// (owns its literal).
extern "C" void fn_8005E308(char* s, float t, float r, float g, float b, float a)
{
    Sphere__EnsureAnimSet(s + 0x1ac, 0);
    Ramp(s, 0x274, 0x200, t, r);
    Ramp(s, 0x2a4, 0x204, t, g);
    Ramp(s, 0x2d4, 0x208, t, b);
    Ramp(s, 0x244, 0x1fc, t, a);
}
