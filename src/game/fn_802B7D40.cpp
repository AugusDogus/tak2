// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_802BFB58(int);
int fn_802BFBEC(int);
int fn_802BFD14(int);
void fn_80320CB8(int, int, int, int);
void fn_80320D68(int, int, int, int);
void fn_803213DC(int, int);
void fn_803205B4(void);

typedef struct { char pad[8]; U16 id; U16 padX; S32 flag; } CapDB;
extern CapDB lbl_803DAE68[];

short fn_802B7D40(void) {
    CapDB *db = lbl_803DAE68;
    unsigned short id = db->id;
    unsigned short w;
    unsigned short h;
    int p;
    if (id == 0) {
        return 0;
    }
    w = (unsigned short)fn_802BFB58(id);
    h = (unsigned short)fn_802BFBEC(id);
    p = fn_802BFD14(id);
    if (p == 0) {
        db->flag = p;
        return 0;
    }
    fn_80320CB8(0, 0, w, h);
    fn_80320D68(w, h, 4, 0);
    fn_803213DC(fn_802BFD14(id), 0);
    fn_803205B4();
    db->flag = 1;
    return (short)id;
}
}
