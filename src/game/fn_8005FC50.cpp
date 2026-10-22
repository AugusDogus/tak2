#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D7018(void*, const char*);
void fn_802D8ADC(void*, float);
void fn_802D8A88(void*, float);
void fn_802D3024(void*, float, float);
void fn_802D32EC(void*, float, float, float, float);
void fn_802D309C(void*, float, float);
void fn_802D3EB8(void*);
void fn_802D3EEC(void*, int);
void fn_802C6DA8(void*, float, float);
void fn_802C71CC(void*, int);
void fn_802C722C(void*, int);
}
static inline char* Trk(char* s, int off) { return F(char*, s, 0x300) + off; }

// Show the element's message at (x, y): fade in, then pop the scale up and back on two tracks
// (owns its literals).
extern "C" void fn_8005FC50(char* s, const char* msg, float x, float y)
{
    char* t = s + 0x19c;
    fn_802D7018(t, msg);
    fn_802D8ADC(t, -4.0f);
    fn_802D8A88(t, 56.0f);
    fn_802D3024(t, x, y);
    fn_802D32EC(t, 1.0f, 1.0f, 0.0f, 1.0f);
    fn_802D309C(t, 0.5f, 0.5f);
    fn_802D3EB8(t);
    fn_802D3EEC(t, 0);
    fn_802C6DA8(Trk(s, 0x304), 0.0f, F(float, s, 0x1fc));
    fn_802C6DA8(Trk(s, 0x304), 0.1f, 1.0f);
    fn_802C71CC(Trk(s, 0x304), 1);
    fn_802C722C(Trk(s, 0x304), 0);
    fn_802C6DA8(Trk(s, 0xf4), 0.0f, 0.2f);
    fn_802C6DA8(Trk(s, 0xf4), 0.25f, 1.25f);
    fn_802C6DA8(Trk(s, 0xf4), 0.5f, 1.0f);
    fn_802C71CC(Trk(s, 0xf4), 1);
    fn_802C722C(Trk(s, 0xf4), 0);
    fn_802C6DA8(Trk(s, 0x124), 0.0f, 0.2f);
    fn_802C6DA8(Trk(s, 0x124), 0.175f, 1.5f);
    fn_802C6DA8(Trk(s, 0x124), 0.5f, 1.0f);
    fn_802C71CC(Trk(s, 0x124), 1);
    fn_802C722C(Trk(s, 0x124), 0);
}
