#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct O { char pad[0x34]; S32 f34, f38, f3c, f40, f44, f48, f4c, f50; };
extern "C" {
extern char lbl_80404C9C[];
extern char lbl_80404C60[];
int DVDGetDriveStatus(void);
int fn_801B97B0(int, int);
void fn_801A0944(char*, void (*)(void));
void fn_8019E800(char*, int, int, void (*)(void));
void fn_8026326C(void);
void fn_802631F4(void);
}
extern "C" int fn_80262F28(O* o)
{
    int r = fn_801B97B0(DVDGetDriveStatus(), 0x11);
    if (r)
        o->f38 = 0;
    if (o->f48) {
        o->f38 = 0;
        r = 0x11;
    }
    if (o->f44) {
        int a = o->f4c;
        if (a == -1) {
            o->f38 = 0;
            r = 0x11;
        } else if (o->f38 != 0 && a <= 1 && a >= 0)
            o->f3c = a == 1;
    }
    o->f44 = 0;
    o->f50 = r;
    int go = 0;
    if (o->f3c) {
        if (o->f38) {
            if (o->f40 == 0 && r == 0) {
                o->f40 = 1;
                o->f44 = r;
                fn_801A0944(lbl_80404C9C, fn_8026326C);
            }
            if (o->f38 == 0)
                go = 1;
        } else
            go = 1;
    } else if (o->f38 == 0)
        go = 1;
    if (go) {
        if (o->f34 == 0 && o->f40 == 0 && o->f50 == 0) {
            o->f48 = o->f50;
            o->f34 = 1;
            fn_8019E800(lbl_80404C60, 0, 0, fn_802631F4);
        }
    }
    return o->f3c;
}
