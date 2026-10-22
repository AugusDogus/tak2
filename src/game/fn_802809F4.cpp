#include "port/types.h"
struct O { char pad[0xc]; F32 fc, f10, f14, f18, f1c, f20; };
extern "C" {
extern GP(void) lbl_804056A0;
extern F32 lbl_80383808[];
extern F32 lbl_8038380C[];
extern F32 lbl_80383810[];
extern F32 lbl_80383814[];
extern F32 lbl_80383818[];
extern char lbl_80383798[];
extern char lbl_803837A4[];
extern char lbl_803837AC[];
extern char lbl_803837B8[];
extern char lbl_803837C4[];
extern char lbl_803837D8[];
extern char lbl_803837EC[];
extern char lbl_80383804[];
void fn_802B1394(void);
void fn_802B1374(void);
void fn_80280E64(void);
void fn_80280E90(void);
void fn_801C1D78(void*, char*);
void fn_801C211C(void*, char*, char*);
void fn_801C2CD4(void*, char*, char*, F32*, char*, void*, void*, int, int, int);
void fn_801C239C(void*, char*);
}
extern "C" void fn_802809F4(O* o, char* nm) {
    o->f10 = lbl_8038380C[0];
    o->f14 = lbl_80383810[0];
    o->f18 = lbl_80383808[0];
    o->f1c = lbl_80383814[0];
    o->f20 = lbl_80383818[0];
    o->fc = lbl_80383808[0];
    fn_801C1D78(lbl_804056A0, nm);
    fn_801C211C(lbl_804056A0, nm, nm);
    fn_801C2CD4(lbl_804056A0, nm, lbl_80383798, &o->fc, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    fn_801C2CD4(lbl_804056A0, nm, lbl_803837AC, &o->f10, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    fn_801C2CD4(lbl_804056A0, nm, lbl_803837B8, &o->f14, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    fn_801C2CD4(lbl_804056A0, nm, lbl_803837C4, &o->f18, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    fn_801C2CD4(lbl_804056A0, nm, lbl_803837D8, &o->f1c, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    fn_801C2CD4(lbl_804056A0, nm, lbl_803837EC, &o->f20, lbl_80383804, (void*)fn_80280E64, (void*)fn_80280E90, 0, -1, 0);
    fn_801C239C(lbl_804056A0, nm);
    fn_801C1D78(lbl_804056A0, nm);
}
