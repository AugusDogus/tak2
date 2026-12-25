// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=10,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=13,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=8,0x9200008c=0x3f800000,0x92000090=0x40000000,0x92000094=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=13,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=5,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=8,0x9200008c=0x3f800000,0x92000090=0x40000000,0x92000094=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0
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
extern GP(char) lbl_80404EDC;                 // front-end state (+0x516c fader)
extern char lbl_803D5340[];                   // message dispatcher
int fn_80143574(St*);
void fn_801C0E70(char*);
int fn_80146658(char*);
void fn_8005559C(char*, int, float, int);     // fade
CamMode* fn_8021467C(char*, int);                // camera mode object by id
void fn_800FE714(CamMode*, int, float, float);
void fn_800FE834(CamMode*, int, float);
void fn_8010F520(Pl*, int);
void fn_801CA6EC(char*, int, int, Pl*, char*);   // post event
}

static inline void RestoreCam(char* c, St* o) {
    char* set;
    switch (((CamMgr*)c)->Mode()) {
    case 13:
        if (fn_8021467C(((CamMgr*)c)->set, 13)->stage != 8) return;
        set = ((CamMgr*)c)->set;
        break;
    case 10:
        set = ((CamMgr*)c)->set;
        break;
    default:
        return;
    }
    c = (char*)fn_8021467C(set, 10);
    fn_800FE714((CamMode*)c, 0, o->dist, 1.0f);
    fn_800FE834((CamMode*)c, 0, o->height);
}
// Leave the state: reset the sub-objects and the fader; if the camera (+0x5bc4 of the body) is in mode 10, or in mode 13
// with its mode-13 object at stage 8, hand this state's distance/height (+0x8c/+0x90) to the mode-10 object; then refresh
// the body, clear its +0x28 and post event 0x8010b.
extern "C" void fn_80142D40(St* o) {
    fn_80143574(o);
    fn_801C0E70(o->c8);
    fn_80146658(o->gun);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0.0f, 0);
    RestoreCam((char*)(CamMgr*)o->pl->cam, o);
    fn_8010F520(o->pl, 0);
    o->pl->ride = 0;
    fn_801CA6EC(lbl_803D5340, 0x8010b, 0, o->pl, 0);
}
