#include "port/types.h"
struct Hook { S32 on; GFN(void, fn, (void*)); GP(void) arg; };
struct Gfx { char pad[0x34]; char x34[4]; S32 x38; };
extern "C" {
extern Hook lbl_803D6B98[6];             // frame hooks
extern S32 lbl_803D6C44[];
extern Gfx gScreenWidth;
int fn_802B3250(void);                   // begin frame
void fn_8029BAB8(void);
void fn_8029EBC0(void);
void fn_80299ED0(void);
void Profiler_Start(int);                   // push heap
void Profiler_Stop(int);                   // pop heap
void fn_8029DC84(void);
void fn_802B39F8(int, char*, int);
void SceneMgr__RenderAll(void);
void fn_802B3734(void);
void fn_802F9D98(void);
void fn_802F9CF4(void);
void fn_8029EBE8(void);
void fn_8029BAC8(void);
int gfxFifoHangCheck(int);                   // end frame
}
// Render one frame, calling the frame hooks at their stages.
extern "C" void fn_80299188(void)
{
    if (!fn_802B3250()) return;
    fn_8029BAB8();
    fn_8029EBC0();
    Hook* h = lbl_803D6B98;
    if (h[0].on) h[0].fn(h[0].arg);
    fn_80299ED0();
    Profiler_Start(0xa);
    fn_8029DC84();
    Profiler_Stop(0xa);
    if (lbl_803D6C44[0]) fn_802B39F8(gScreenWidth.x38, gScreenWidth.x34, 0);
    SceneMgr__RenderAll();
    if (h[3].on) h[3].fn(h[3].arg);
    fn_802B3734();
    fn_802F9D98();
    fn_802F9CF4();
    Profiler_Start(5);
    fn_8029EBE8();
    Profiler_Stop(5);
    if (h[4].on) h[4].fn(h[4].arg);
    if (h[5].on) h[5].fn(h[5].arg);
    fn_8029BAC8();
    gfxFifoHangCheck(0);
}
