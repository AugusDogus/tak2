#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCB4[];
int Sfx_Play2D(char*, float, int, float);
void CTextItem_SetText(void*, const char*);
void* fn_802D8B5C(void*, float, float, float, float, float, int);
void fn_802D83EC(void*, void*);
void CMenuItem_SetColor(void*, float, float, float, float);
void UiAnimator__ClearKeys(void*);
void fn_802C6DA8(void*, float, float);
void fn_802C71CC(void*, int);
void UiAnimator__Restart(void*, int);
}
struct Style { char d[0x4c]; };
static inline char* Trk(char* s, int off) { return F(char*, s, 0x1458) + off; }

// Show the caption msg in colour (r, g, b, a) for time t: sound cue, new style, then pop the scale
// (two tracks) and fade (third track) over t (owns its literals).
extern "C" void fn_800607A0(char* s, const char* msg, float t, float r, float g, float b, float a)
{
    Sfx_Play2D(lbl_8034CCB4, 1.0f, 0, 0.0f);
    char* c = s + 0x12f4;
    CTextItem_SetText(c, msg);
    fn_802D83EC(c, fn_802D8B5C(new Style, 0.8f, 1.2f, 0.5f, 60.0f, 0.0f, 1));
    CMenuItem_SetColor(c, r, g, b, a);
    UiAnimator__ClearKeys(Trk(s, 0xf4));
    fn_802C6DA8(Trk(s, 0xf4), 0.0f, 2.0f);
    float t1 = t * 0.1f;
    fn_802C6DA8(Trk(s, 0xf4), t1, 1.0f);
    fn_802C6DA8(Trk(s, 0xf4), t, 1.3f);
    fn_802C71CC(Trk(s, 0xf4), 1);
    UiAnimator__Restart(Trk(s, 0xf4), 0);
    UiAnimator__ClearKeys(Trk(s, 0x124));
    fn_802C6DA8(Trk(s, 0x124), 0.0f, 2.0f);
    fn_802C6DA8(Trk(s, 0x124), t1, 1.0f);
    fn_802C6DA8(Trk(s, 0x124), t, 1.3f);
    fn_802C71CC(Trk(s, 0x124), 1);
    UiAnimator__Restart(Trk(s, 0x124), 0);
    UiAnimator__ClearKeys(Trk(s, 0x304));
    fn_802C6DA8(Trk(s, 0x304), 0.0f, 0.0f);
    fn_802C6DA8(Trk(s, 0x304), t1, 1.0f);
    fn_802C6DA8(Trk(s, 0x304), t * 0.9f, 1.0f);
    fn_802C6DA8(Trk(s, 0x304), t, 0.0f);
    fn_802C71CC(Trk(s, 0x304), 1);
    UiAnimator__Restart(Trk(s, 0x304), 0);
}
