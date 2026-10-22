#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/rayhit.h"

extern "C" unsigned lbl_80406FC8;

// Cast a ray straight down from start (+ this[0x1c] in y); returns the hit height (start.y when
// nothing was hit) and writes the surface normal-ish vector for terrain/object hits to out.
extern "C" float fn_802EB94C(char* self, Vec3f* start, Vec3f* out) {
    RayQuery rq;
    char* R = (char*)&rq + 0x5c;
    float y;
    RayQueryInit(&rq, Vec3f(start->x, start->y + F(float, self, 0x1c), start->z), -1.0f, 0.0f);
    char* n = RayQueryCastNode(&rq);
    if (!n) {
        out->z = 0.0f;
        out->y = 1.0f;
        out->x = 0.0f;
        y = start->y;
    } else {
        unsigned f = F(unsigned, R, 0x1c) & lbl_80406FD8;
        if (f == lbl_80406FC4 || f == lbl_80406FC8) {
            char* sub = F(char*, R, 0x2c);
            switch (F(int, sub, 0x14)) {
            case 0: {
                char* p = sub + 0x34;
                if (F(int, sub, 0x34) == 0) p = 0;
                char* q = F(char*, p, 0);
                Vec3f t = F(Vec3f, q, 8);
                *out = t;
                break;
            }
            case 1:
                *out = F(Vec3f, sub, 0x88);
                break;
            case 4:
                *out = F(Vec3f, sub, 0x70);
                break;
            }
        }
        y = F(float, R, 0x38);
    }
    fn_80004020(&rq, 2);
    return y;
}
