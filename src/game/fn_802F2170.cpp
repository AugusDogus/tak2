#include "port/types.h"
struct O { char pad[0x10]; S32 i10, i14; char pad2[0x38 - 0x18]; S32 i38; };
extern "C" {
extern GP(void) lbl_804056A0;
extern char lbl_8038A380[];
extern char lbl_8038A388[];
extern char lbl_8038A390[];
extern char lbl_8038A398[];
extern F32 lbl_8038A3A4[];
extern char lbl_803A9718[];
extern S32 lbl_80405958;
void fn_801C211C(void*, char*, char*);
void fn_801C2EC4(void*, char*, char*, S32*, int, int, int);
void fn_801C3164(void*, char*, char*, S32*, int, int, int, int);
void fn_801C2AE0(void*, char*, char*, S32*, int, int, int, int, float);
void fn_801C239C(void*, char*);
void fn_801C1D78(void*, char*);
int fn_802F34BC(O*, char*, int);
}
extern "C" int fn_802F2170(O* o, char* nm, char* p, int q) {
    char* t = lbl_8038A380;
    fn_801C211C(lbl_804056A0, t, nm);
    fn_801C2EC4(lbl_804056A0, t, lbl_8038A388, &o->i10, 0, -1, 0);
    fn_801C3164(lbl_804056A0, t, lbl_8038A390, &o->i14, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, t, lbl_8038A398, &o->i38, 0, 0, -1, 0, lbl_8038A3A4[0]);
    if (nm && *nm) {
        fn_801C239C(lbl_804056A0, t);
        fn_801C1D78(lbl_804056A0, t);
    }
    if (o->i10 == 0) return 1;
    if (!p) {
        q = lbl_80405958;
        p = lbl_803A9718;
    }
    return fn_802F34BC(o, p, q);
}
