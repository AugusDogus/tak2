struct V3 { float x, y, z; };
union FB { float f; unsigned u; };
extern "C" {
extern float lbl_8037CB08[];
float fn_8018CF54(float);
}
struct O { char pad[0x34]; V3 p; char pad2[0x64 - 0x40]; float f64; float pad3; float f6c; };
extern "C" void fn_801E28D0(float scale, O* o, V3* v)
{
    V3 d;
    d.x = o->p.x - v->x;
    d.y = o->p.y - v->y;
    d.z = o->p.z - v->z;
    *v = d;
    V3 sq;
    sq.x = v->x * v->x;
    sq.y = v->y * v->y;
    sq.z = v->z * v->z;
    FB len;
    FB one;
    len.f = fn_8018CF54(sq.x + sq.y + sq.z);
    one.f = lbl_8037CB08[0];
    unsigned ea = (len.u << 1) >> 24;
    int tiny;
    if (ea != 0) {
        unsigned eb = (one.u << 1) >> 24;
        tiny = eb >= ea + 0x7f;
    } else {
        tiny = 1;
    }
    if (!tiny) {
        float k = lbl_8037CB08[0] / len.f;
        V3 n;
        n.x = v->x * k;
        n.z = v->z * k;
        n.y = v->y * k;
        *v = n;
    }
    V3 m;
    m.x = v->x * scale;
    m.y = v->y * scale;
    m.z = v->z * scale;
    *v = m;
    o->f64 = v->x;
    o->f6c = v->z;
}
