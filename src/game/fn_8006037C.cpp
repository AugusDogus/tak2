#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D4BDC(void*, float, float, float, float);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
}
static inline char* Trk(char* s, int off) { return F(char*, s, 0x688) + off; }

// Set the meter to fill v: directly on the bar sprite, or animated on the two fill tracks when
// the element has an animator (owns its literals).
extern "C" void fn_8006037C(char* s, float v)
{
    if (!F(char*, s, 0x688)) {
        fn_802D4BDC(s + 0x524, 0.0f, 1.0f - v, 1.0f, 1.0f);
        return;
    }
    float from = F(float, s, 0x618);
    fn_802C6DA8(Trk(s, 0x9f4), 0.0f, from);
    float to = 1.0f - v;
    fn_802C6DA8(Trk(s, 0x9f4), 0.3f, to);
    UiAnimator__Restart(Trk(s, 0x9f4), 0);
    fn_802C6DA8(Trk(s, 0xa54), 0.0f, from);
    fn_802C6DA8(Trk(s, 0xa54), 0.3f, to);
    UiAnimator__Restart(Trk(s, 0xa54), 0);
}
