#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036A378[];
extern char lbl_8036A438[];
extern char lbl_80379690[];
extern char lbl_80379750[];
extern char lbl_803D617C[];
extern GP(char) lbl_8040594C;
void fn_802E8364(char*, S32*);
void fn_80294BF0(char*);
void fn_80278990(char*, char*);
void fn_8007F834(char*);
void fn_801B2934(char*, int);
void fn_8025013C(char*, int);
}
// Destructor body: release the shadow, the effect and the registered sound, then the bases.
extern "C" void fn_80078328(char* o, int flag)
{
    F(char*, o, 0x190) = lbl_8036A378;
    F(char*, o, 0x30) = lbl_8036A438;
    if (F(int, o, 0x3b4)) fn_802E8364(lbl_8040594C, &F(int, o, 0x3b4));
    if (F(char*, o, 0x370)) {
        fn_80294BF0(F(char*, o, 0x370));
        F(char*, o, 0x370) = 0;
    }
    if (F(char*, o, 0x420)) {
        fn_80278990(lbl_803D617C, F(char*, o, 0x420));
        if (F(char*, o, 0x420)) delete F(char*, o, 0x420);
        F(char*, o, 0x420) = 0;
    }
    fn_8007F834(o);
    F(char*, o, 0x190) = lbl_80379690;
    F(char*, o, 0x30) = lbl_80379750;
    fn_801B2934(o + 0x190, 0);
    fn_8025013C(o, flag);
}
