#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct O { char pad[0x34]; V3 p; };
extern "C" {
extern F32 lbl_80406F68;
extern const F32 lbl_8037DBC8[];
extern const F32 lbl_8037DBCC[];
float fn_8018C24C(float, float);
float fn_8018CF54(float);
void fn_802057D4(float, float, float, O*);
void fn_80205B5C(float, float, float, O*);
}
static inline float At2(float y, float x)
{
    float a;
    if (x == lbl_8037DBC8[0]) {
        if (y == lbl_8037DBC8[0])
            a = lbl_8037DBC8[0];
        else if (y > lbl_8037DBC8[0])
            a = lbl_80406F68 * lbl_8037DBCC[0];
        else
            a = -lbl_80406F68 * lbl_8037DBCC[0];
    } else
        a = fn_8018C24C(y, x);
    return a;
}
extern "C" void fn_802062E4(O* o, V3* t, float a, float b)
{
    V3 d;
    d.z = t->z - o->p.z;
    d.x = t->x - o->p.x;
    d.y = t->y - o->p.y;
    float ny = -d.y;
    float len = fn_8018CF54(d.x * d.x + d.z * d.z);
    fn_802057D4(At2(ny, len), a, b, o);
    fn_80205B5C(At2(d.x, d.z), a, b, o);
}
