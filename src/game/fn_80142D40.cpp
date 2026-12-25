#include "port/types.h"
#include "game/vtab.h"
struct Cam { char pad[0xc]; VS4(a) virtual int Mode(); };
struct CamMode { char p0[0x18]; S32 stage; char p1c[0x144]; F32 dist, height; };
struct CamMgr {
    char p0[0x70]; char set[0x10]; GP(Cam) cur;
    int Mode() { int id; if (!cur) id = 0; else id = cur->Mode(); return id; }
};
struct Pl { char p0[0x28]; S32 ride; char p2c[0x5bc4 - 0x2c]; GP(CamMgr) cam; };
struct St { GP(Pl) pl; char p4[0x88]; F32 dist, height; char p94[0x34]; char c8[0x1c]; char gun[4]; };
extern "C" {
extern GP(char) gGame;                 // front-end state (+0x516c fader)
extern char gEvents[];                   // message dispatcher
int fn_80143574(St*);
void SfxLoop_Stop(char*);
int fn_80146658(char*);
void CGameMgr_ShowHint(char*, int, float, int);     // fade
CamMode* CameraList_Find(char*, int);                // camera mode object by id
void fn_800FE714(CamMode*, int, float, float);
void fn_800FE834(CamMode*, int, float);
void fn_8010F520(Pl*, int);
void CEventDispatcher_Send(char*, int, int, Pl*, char*);   // post event
}

static inline void RestoreCam(char* c, St* o) {
    char* set;
    switch (((CamMgr*)c)->Mode()) {
    case 13:
        if (CameraList_Find(((CamMgr*)c)->set, 13)->stage != 8) return;
        set = ((CamMgr*)c)->set;
        break;
    case 10:
        set = ((CamMgr*)c)->set;
        break;
    default:
        return;
    }
    c = (char*)CameraList_Find(set, 10);
    fn_800FE714((CamMode*)c, 0, o->dist, 1.0f);
    fn_800FE834((CamMode*)c, 0, o->height);
}
// Leave the state: reset the sub-objects and the fader; if the camera (+0x5bc4 of the body) is in mode 10, or in mode 13
// with its mode-13 object at stage 8, hand this state's distance/height (+0x8c/+0x90) to the mode-10 object; then refresh
// the body, clear its +0x28 and post event 0x8010b.
extern "C" void fn_80142D40(St* o) {
    fn_80143574(o);
    SfxLoop_Stop(o->c8);
    fn_80146658(o->gun);
    CGameMgr_ShowHint(gGame + 0x516c, 0, 0.0f, 0);
    RestoreCam((char*)(CamMgr*)o->pl->cam, o);
    fn_8010F520(o->pl, 0);
    o->pl->ride = 0;
    CEventDispatcher_Send(gEvents, 0x8010b, 0, o->pl, 0);
}
