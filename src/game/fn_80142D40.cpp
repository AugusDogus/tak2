#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) lbl_80404EDC;                 // front-end state (+0x516c fader)
extern char lbl_803D5340[];                   // message dispatcher
extern F32 lbl_8036313C[], lbl_80363140[];
void fn_80143574(char*);
void fn_801C0E70(char*);
void fn_80146658(char*);
void fn_8005559C(char*, int, int, float);     // fade
char* fn_8021467C(char*, int);                // camera mode object by id
void fn_800FE714(char*, int, float, float);
void fn_800FE834(char*, int, float);
void fn_8010F520(char*, int);
void fn_801CA6EC(char*, int, int, char*, char*);   // post event
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=10,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=13,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=8,0x9200008c=0x3f800000,0x92000090=0x40000000,0x92000094=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=13,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000028=5,fn_8021467C=0x92500000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0x92300000,0x9230000c=0x92310000,0x92310028=0,0x9231002c=0x93000028,0x92500018=8,0x9200008c=0x3f800000,0x92000090=0x40000000,0x92000094=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0
// Leave the state: reset the sub-objects and the fader; if the camera (+0x5bc4 of the body) is in mode 10, or in mode 13
// with its mode-13 object at stage 8, hand this state's distance/height (+0x8c/+0x90) to the mode-10 object; then refresh
// the body, clear its +0x28 and post event 0x8010b.
extern "C" void fn_80142D40(char* o) {
    fn_80143574(o);
    fn_801C0E70(o + 0xc8);
    fn_80146658(o + 0xe4);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, lbl_8036313C[0]);
    char* cam = F(GP(char), F(GP(char), o, 0), 0x5bc4);
    char* cur = F(GP(char), cam, 0x80);
    int mode;
    if (!cur) mode = 0;
    else mode = VFN(int, (char*), cur, 0xc, 0x28)(VTHIS(cur, 0xc, 0x28));
    if (mode == 10 || (mode == 13 && F(S32, fn_8021467C(cam + 0x70, 13), 0x18) == 8)) {
        char* m = fn_8021467C(cam + 0x70, 10);
        fn_800FE714(m, 0, F(F32, o, 0x8c), lbl_80363140[0]);
        fn_800FE834(m, 0, F(F32, o, 0x90));
    }
    fn_8010F520(F(GP(char), o, 0), 0);
    F(S32, F(GP(char), o, 0), 0x28) = 0;
    fn_801CA6EC(lbl_803D5340, 0x8010b, 0, F(GP(char), o, 0), 0);
}
