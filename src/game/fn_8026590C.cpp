// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
struct V3 { float x, y, z; };
struct S { char pad[4]; float sy; float sxz; int p0; int p1; float c0; float c1; float c2; float c3; float c4; float c5; unsigned cnt; };
struct In { char pad[4]; V3 p; };
struct R { V3 pos; V3 vel; F32 a; F32 b; F32 c; F32 d; };
extern "C" {
extern F32 lbl_80381D8C[];
extern F32 lbl_80381D90[];
int fn_8020CB54(int, int);
float fn_8020CAB0(void);
float fn_8020CA60(void);
}
extern "C" int fn_8026590C(S* s, In* in, unsigned a, R* r)
{
    if (a < s->cnt)
        return 0;
    s->cnt = a + fn_8020CB54(s->p0, s->p1);
    r->pos = in->p;
    float x = fn_8020CAB0() * s->sxz;
    float y = fn_8020CA60() * s->sy;
    float z = fn_8020CAB0() * s->sxz;
    V3 n;
    n.x = r->pos.x + x;
    n.y = r->pos.y + y;
    n.z = r->pos.z + z;
    r->pos = n;
    r->vel.x = lbl_80381D8C[0];
    r->vel.y = lbl_80381D8C[0];
    r->vel.z = lbl_80381D8C[0];
    float v = s->c0 + fn_8020CAB0() * s->c1 * s->c0;
    float lo = lbl_80381D8C[0];
    float hi = lbl_80381D90[0];
    if (!(v >= lo))
        v = lo;
    else if (v > hi)
        v = hi;
    r->a = v;
    r->b = s->c2 + fn_8020CAB0() * s->c3 * s->c2;
    r->c = s->c4;
    r->d = s->c5;
    return 1;
}
