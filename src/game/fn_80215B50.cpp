#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802159E0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
struct Path { S32 a[4]; };
struct Ease { S32 a[2]; };
struct PathCamera {
    char p0[0x10];
    Vec3f pos, look;
    Vec3f posTo, lookTo, posFrom, lookFrom;
    F32 posTime, posLeft, lookTime, lookLeft;
    Path posPath; Ease posEase;
    Path lookPath; Ease lookEase;
    GP(char) script; S32 scriptDone; S32 doneMsg;
};
extern "C" {
extern F32 lbl_803D5278[];
extern char lbl_803D5340[];
int fn_802A5A0C(void*, int, unsigned short);
void fn_801CA6EC(void*, int, int, int, int);
int fn_802159E0(Path*);
int fn_80215820(Ease*);
float fn_80215838(Ease*, float);
void fn_802159F8(Path*, Vec3f*, int, float);
Vec3f fn_80215DEC(float, Vec3f*, Vec3f*);
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);
}
// Runs the camera script, moves position and look point along their paths and builds the view matrix.
extern "C" void fn_80215B50(PathCamera* o, void* out)
{
    if (o->script) {
        if (o->scriptDone) {
            delete o->script;
            o->script = 0;
            o->scriptDone = 0;
            if (o->doneMsg) fn_801CA6EC(lbl_803D5340, o->doneMsg, 0, 0, 0);
        } else {
            fn_802A5A0C(o->script, 3, (int)(lbl_803D5278[0] * 300.0f));
        }
    }
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (o->posLeft > 0.0f) {
        o->posLeft -= lbl_803D5278[0];
        if (o->posLeft < 0.0f) o->posLeft = 0.0f;
        float f = 1.0f - o->posLeft / o->posTime;
        if (fn_802159E0(&o->posPath)) {
            if (fn_80215820(&o->posEase)) f = fn_80215838(&o->posEase, o->posTime - o->posLeft) * 0.01f;
            fn_802159F8(&o->posPath, &o->pos, 0, f);
        } else {
            o->pos = fn_80215DEC(f, &o->posFrom, &o->posTo);
        }
    }
    if (o->lookLeft > 0.0f) {
        o->lookLeft -= lbl_803D5278[0];
        if (o->lookLeft < 0.0f) o->lookLeft = 0.0f;
        float f = 1.0f - o->lookLeft / o->lookTime;
        if (fn_802159E0(&o->lookPath)) {
            if (fn_80215820(&o->lookEase)) f = fn_80215838(&o->lookEase, o->posTime - o->posLeft) * 0.01f;
            fn_802159F8(&o->lookPath, &o->look, 0, f);
        } else {
            o->look = fn_80215DEC(f, &o->lookFrom, &o->lookTo);
        }
    }
    fn_8021428C(&o->pos, &o->look, &up, out);
}
