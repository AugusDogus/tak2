#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Obj { F32 m[12]; char pad[0xa0 - 0x30]; V3 q; };
struct Lst { U16 n; char pad[2]; GP(char) arr; };
struct B { char pad[0x2c]; GP(Lst) l; };
extern "C" {
extern const F32 lbl_80380878[];
extern const F32 lbl_8038087C[];
void fn_802416FC(void*, void*, V3*);
}
extern "C" void fn_80241530(void* a, B* b, char* ob, int flag, V3* out)
{
    F32* m = (F32*)ob;
    V3* p0 = (V3*)(ob + 0x30);
    V3* q = (V3*)(ob + 0xa0);
    V3 d(q->x - p0->x, q->y - p0->y, q->z - p0->z);
    V3 r(d.x * m[0] + d.y * m[1] + d.z * m[2], d.x * m[4] + d.y * m[5] + d.z * m[6], d.x * m[8] + d.y * m[9] + d.z * m[10]);
    *out = r;
    if (!(out->x >= lbl_80380878[0]))
        out->x = -out->x;
    if (!(out->y >= lbl_80380878[0]))
        out->y = -out->y;
    if (!(out->z >= lbl_80380878[0]))
        out->z = -out->z;
    fn_802416FC(a, ob, out);
    if (flag) {
        int i = 0;
        char* p = b->l->arr;
        if (i < b->l->n) {
            do {
                if (*(unsigned char*)(p + 0xce) == *(unsigned char*)(ob + 0xc9))
                    fn_802416FC(a, p, out);
                i++;
                p += 0xf0;
            } while (i < b->l->n);
        }
    }
    if (!(out->x >= lbl_8038087C[0]))
        out->x = lbl_8038087C[0];
    if (!(out->y >= lbl_8038087C[0]))
        out->y = lbl_8038087C[0];
    if (!(out->z >= lbl_8038087C[0]))
        out->z = lbl_8038087C[0];
}
