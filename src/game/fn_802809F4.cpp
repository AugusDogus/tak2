#include "port/types.h"
struct O { char pad[0xc]; F32 fc, f10, f14, f18, f1c, f20; };
extern "C" {
extern GP(void) gConsole;





extern char lbl_80383798[];
extern char lbl_803837A4[];
extern char lbl_803837AC[];
extern char lbl_803837B8[];
extern char lbl_803837C4[];
extern char lbl_803837D8[];
extern char lbl_803837EC[];
extern char lbl_80383804[];
int fn_802B1394(void);
void fn_802B1374(void);
int fn_80280E64(void);
int MeshLOD__CosSquaredToDegrees(void);
int fn_801C1D78(void*, char*);
int fn_801C211C(void*, char*, char*);
int VarRealUnit__Create(void*, char*, char*, F32*, char*, void*, void*, int, int, int);
int CConsole_ExecVarFile(void*, char*);
}
extern "C" void fn_802809F4(O* o, char* nm) {
    o->fc = 1e+02f; o->f10 = 4e+02f;
    o->f14 = 9e+02f;
    o->f18 = 1e+02f;
    o->f1c = 2.5e+03f;
    o->f20 = 0.42f;
    
    fn_801C1D78(gConsole, nm);
    fn_801C211C(gConsole, nm, nm);
    VarRealUnit__Create(gConsole, nm, lbl_80383798, &o->fc, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    VarRealUnit__Create(gConsole, nm, lbl_803837AC, &o->f10, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    VarRealUnit__Create(gConsole, nm, lbl_803837B8, &o->f14, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    VarRealUnit__Create(gConsole, nm, lbl_803837C4, &o->f18, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    VarRealUnit__Create(gConsole, nm, lbl_803837D8, &o->f1c, lbl_803837A4, (void*)fn_802B1394, (void*)fn_802B1374, 0, -1, 0);
    VarRealUnit__Create(gConsole, nm, lbl_803837EC, &o->f20, lbl_80383804, (void*)fn_80280E64, (void*)MeshLOD__CosSquaredToDegrees, 0, -1, 0);
    CConsole_ExecVarFile(gConsole, nm);
    fn_801C1D78(gConsole, nm);
}
