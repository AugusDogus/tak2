// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct V3 { float x, y, z; };
union FB { float f; unsigned u; };
struct S2 { char pad[0x14]; int kind; char pad2[4]; };
struct S1 { char pad[0x1c]; S2* s; };
struct B { char pad[0x1c]; S1* s; };
struct O { char pad[0x34]; V3 p; char pad2[0x260 - 0x40]; int f260; };
extern "C" {
extern unsigned lbl_803C5CFC[];
extern float lbl_8037DCC4[];
extern float lbl_8037DCC8[];
V3* fn_8022E5A8(void*);
float fn_8018CF54(float);
void fn_8020B2D8(O*, V3*, V3*, int, void*);
}
extern "C" void fn_8020B0E4(O* o, unsigned* a, B* b)
{
    void* mark = 0;
    if ((a[0] & lbl_803C5CFC[1]) == lbl_803C5CFC[0])
        mark = a;
    V3 pos = o->p;
    V3 dir;
    dir.x = lbl_8037DCC4[0];
    dir.z = lbl_8037DCC4[0];
    float B2 = lbl_8037DCC8[0];
    dir.y = B2;
    if (b->s && b->s->s->kind == 2) {
        V3* v = fn_8022E5A8(b->s->s);
        dir = *v;
        V3 sq;
        sq.x = dir.x * dir.x;
        sq.y = dir.y * dir.y;
        sq.z = dir.z * dir.z;
        FB len;
        FB one;
        len.f = fn_8018CF54(sq.x + sq.y + sq.z);
        one.f = B2;
        unsigned ea = (len.u << 1) >> 24;
        int tiny;
        if (ea != 0) {
            unsigned eb = (one.u << 1) >> 24;
            tiny = eb >= ea + 0x7f;
        } else {
            tiny = 1;
        }
        int ok = 0;
        if (!tiny) {
            float k = lbl_8037DCC8[0] / len.f;
            V3 n;
            n.x = dir.x * k;
            n.z = dir.z * k;
            n.y = dir.y * k;
            dir = n;
            ok = 1;
        }
        if (!ok) {
            dir.z = lbl_8037DCC4[0];
            dir.y = lbl_8037DCC8[0];
            dir.x = lbl_8037DCC4[0];
        }
    }
    fn_8020B2D8(o, &pos, &dir, 0, mark);
    o->f260 = 1;
}
