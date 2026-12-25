#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void CTextItem_SetText(void*, const char*);
void fn_802D8ADC(void*, float);
void fn_802D8A88(void*, float);
void fn_802D3024(void*, float, float);
void CMenuItem_SetColor(void*, float, float, float, float);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3EB8(void*);
void Sphere__EnsureAnimSet(void*, int);
void fn_802C6DA8(void*, float, float);
void fn_802C71CC(void*, int);
void UiAnimator__Restart(void*, int);
}
static inline char* Trk(char* s, int off) { return F(char*, s, 0x300) + off; }

// Show the element's message at (x, y): fade in, then pop the scale up and back on two tracks
// (owns its literals).
extern "C" void fn_8005FC50(char* s, const char* msg, float x, float y)
{
    char* t = s + 0x19c;
    CTextItem_SetText(t, msg);
    fn_802D8ADC(t, -4.0f);
    fn_802D8A88(t, 56.0f);
    fn_802D3024(t, x, y);
    CMenuItem_SetColor(t, 1.0f, 1.0f, 0.0f, 1.0f);
    CMenuItem_SetSize(t, 0.5f, 0.5f);
    fn_802D3EB8(t);
    Sphere__EnsureAnimSet(t, 0);
    fn_802C6DA8(Trk(s, 0x304), 0.0f, F(float, s, 0x1fc));
    fn_802C6DA8(Trk(s, 0x304), 0.1f, 1.0f);
    fn_802C71CC(Trk(s, 0x304), 1);
    UiAnimator__Restart(Trk(s, 0x304), 0);
    fn_802C6DA8(Trk(s, 0xf4), 0.0f, 0.2f);
    fn_802C6DA8(Trk(s, 0xf4), 0.25f, 1.25f);
    fn_802C6DA8(Trk(s, 0xf4), 0.5f, 1.0f);
    fn_802C71CC(Trk(s, 0xf4), 1);
    UiAnimator__Restart(Trk(s, 0xf4), 0);
    fn_802C6DA8(Trk(s, 0x124), 0.0f, 0.2f);
    fn_802C6DA8(Trk(s, 0x124), 0.175f, 1.5f);
    fn_802C6DA8(Trk(s, 0x124), 0.5f, 1.0f);
    fn_802C71CC(Trk(s, 0x124), 1);
    UiAnimator__Restart(Trk(s, 0x124), 0);
}
