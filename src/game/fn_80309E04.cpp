#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
struct M44 { F32 m[16]; };
struct V4 { F32 x, y, z, w; };
extern "C" {
extern S32 lbl_8040610C;                 // guard of lbl_803E7590
extern S32 lbl_80406110;                 // guard of lbl_803E75A0
extern V4 lbl_803E7590;                  // colour ceiling (255 x4)
extern V4 lbl_803E75A0;                  // colour floor (0 x4)
extern S32 lbl_803D6BF0[];               // debug: force the flat colour
extern char lbl_803E3BFC[];              // noise generator state
extern F32 lbl_80406F6C;                 // 2 * pi
void fn_802C0C7C(char*);                 // lock vertex buffer
void fn_802C0E3C(char*);                 // unlock vertex buffer
M44* fn_802BA2CC(int);                   // camera matrix
M44* fn_802C137C(M44*, const M44*);      // matrix copy  out a1=16 in a2=16
void fn_8000FBA0(M44*, M44*);            // matrix copy  out a1=16 in a2=16
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
float fn_8018D35C(float);                // floor
float fn_8018C698(float, float);         // fmod
float fn_802F4430(char*, float, float);  // noise
}

static inline float Clamp255(float v) {
    float r;
    if (!(v >= 0.0f)) r = 0.0f;
    else { r = v; if (!(v <= 255.0f)) r = 255.0f; }
    return r;
}
// Affine point transform (row vector).
static inline void Xf(Vec3f* o, float x, float y, float z, const M44* R) {
    float ox = x * R->m[0] + y * R->m[4] + z * R->m[8] + R->m[12];
    float oy = x * R->m[1] + y * R->m[5] + z * R->m[9] + R->m[13];
    float oz = x * R->m[2] + y * R->m[6] + z * R->m[10] + R->m[14];
    o->x = ox; o->y = oy; o->z = oz;
}

// Builds the vertices of a tapering tube ("tornado"/beam effect) `p`: (count+1) rings (p+0x84) of p+0x80
// vertices along the axis p+0x54 from the origin p+0x48. Per ring: colour and alpha are a three-key
// gradient (p+0xb8/0xc8/0xd8, alpha p+0xe8/0xec/0xf0, keys at time p+0x8c and p+0x90) scaled by the
// intensity p+0x7c; the ring is twisted around the axis and shifted back along it. Per vertex: position on
// the ring (radius = running length), displaced along the axis by the wave generator p+0x94, packed colour,
// and a projected screen-space texture coordinate from M * camera.
extern "C" void fn_80309E04(char* p, M44* M) {
    if (lbl_8040610C == 0) {
        lbl_803E7590.w = 255.0f; lbl_803E7590.x = 255.0f; lbl_8040610C = 1;
        lbl_803E7590.y = 255.0f; lbl_803E7590.z = 255.0f;
    }
    if (lbl_80406110 == 0) {
        lbl_803E75A0.w = 0.0f; lbl_803E75A0.x = 0.0f; lbl_80406110 = 1;
        lbl_803E75A0.y = 0.0f; lbl_803E75A0.z = 0.0f;
    }
    fn_802C0C7C(F(GP(char), p, 0xac));
    float segStep = F(F32, p, 0x90) / (float)F(S32, p, 0x84);
    float t = 0.0f;
    M44* cam = fn_802BA2CC(0);
    PORT_TEMP0(M44, VP);
    PORT_TEMP0(M44, tmp);
    int i, k;
    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            VP.m[i * 4 + k] = M->m[i * 4 + 0] * cam->m[k] + M->m[i * 4 + 1] * cam->m[4 + k]
                            + M->m[i * 4 + 2] * cam->m[8 + k] + M->m[i * 4 + 3] * cam->m[12 + k];
    fn_802C137C(&tmp, &VP);
    M44 X = tmp;
    int si = 0;
    if (F(S32, p, 0x84) + 1 <= 0) goto done;
    do {
        // gradient
        Vec3f c3;
        float al, fade;
        float key = F(F32, p, 0x8c);
        if (!(t >= key)) {
            float u = t / key;
            fade = 1.0f;
            c3 = (F(Vec3f, p, 0xc8) - F(Vec3f, p, 0xb8)) * u + F(Vec3f, p, 0xb8);
            al = (F(F32, p, 0xec) - F(F32, p, 0xe8)) * u + F(F32, p, 0xe8);
        } else {
            float u = (t - key) / (F(F32, p, 0x90) - key);
            if (!(u >= 0.0f)) u = 0.0f;
            else if (!(u <= 1.0f)) u = 1.0f;
            c3 = (F(Vec3f, p, 0xd8) - F(Vec3f, p, 0xc8)) * u + F(Vec3f, p, 0xc8);
            al = (F(F32, p, 0xf0) - F(F32, p, 0xec)) * u + F(F32, p, 0xec);
            fade = 1.0f - u;
        }
        c3 = c3 * 128.0f; al = al * 128.0f;
        Vec3f mid(128.0f, 128.0f, 128.0f);
        float in = F(F32, p, 0x7c);
        float a3 = al * in;
        Vec3f g3 = (c3 - mid) * in + mid;
        V4 g;
        g.x = g3.x; g.y = g3.y; g.z = g3.z; g.w = 1.0f;
        V4 h;
        h.x = g.x; if (!(lbl_803E75A0.x <= g.x)) h.x = lbl_803E75A0.x;
        h.y = g.y; if (!(lbl_803E75A0.y <= g.y)) h.y = lbl_803E75A0.y;
        h.z = g.z; if (!(lbl_803E75A0.z <= g.z)) h.z = lbl_803E75A0.z;
        h.w = g.w; if (!(lbl_803E75A0.w <= g.w)) h.w = lbl_803E75A0.w;
        V4 C;
        C.x = h.x; if (!(lbl_803E7590.x >= h.x)) C.x = lbl_803E7590.x;
        C.y = h.y; if (!(lbl_803E7590.y >= h.y)) C.y = lbl_803E7590.y;
        C.z = h.z; if (!(lbl_803E7590.z >= h.z)) C.z = lbl_803E7590.z;
        C.w = h.w; if (!(lbl_803E7590.w >= h.w)) C.w = lbl_803E7590.w;
        float a0 = 0.0f;
        if (!(a3 <= 0.0f)) a0 = a3;
        float a1 = 128.0f;
        if (!(a0 >= 128.0f)) a1 = a0;
        float fr = Clamp255(C.x + C.x);
        float fgv = C.y + C.y;
        float fg = 0.0f;
        if (!(fgv < 0.0f)) { fg = fgv; if (!(fgv <= 255.0f)) fg = 255.0f; }
        float fb = Clamp255(C.z + C.z);
        float fa = Clamp255(a1 + a1);
        unsigned col = ((int)fr << 24) | ((int)fg << 16) | ((int)fb << 8) | (int)fa;
        if (lbl_803D6BF0[0] != 0) col = 0x80000080;

        float sv;
        float per = F(F32, p, 0xf8);
        if (per == 0.0f) sv = fn_8018D424(F(F32, p, 0xfc));
        else sv = fn_8018D424(F(F32, p, 0xfc) + F(F32, p, 0x78) / per);
        float tnext = t + segStep;
        float q = 1.0f - t / F(F32, p, 0x90);
        q = q * q;
        float tw0 = F(F32, p, 0x100) * q * lbl_80406F6C;
        float tw = F(F32, p, 0xf4) * F(F32, p, 0x7c) * F(F32, p, 0x7c) * sv * lbl_80406F6C;
        tw = tw * q + tw0;
        float ts = fn_8018D424(tw);
        float tc = fn_8018D25C(tw);
        M44 R;
        R.m[0] = tc; R.m[1] = ts; R.m[2] = 0.0f; R.m[3] = 0.0f;
        R.m[4] = -ts; R.m[5] = tc; R.m[6] = 0.0f; R.m[7] = 0.0f;
        R.m[8] = 0.0f; R.m[9] = 0.0f; R.m[10] = 1.0f; R.m[11] = 0.0f;
        R.m[12] = 0.0f; R.m[13] = 0.0f; R.m[14] = 0.0f; R.m[15] = 1.0f;
        float u1 = 1.0f - t / F(F32, p, 0x90);
        float pull = F(F32, p, 0x104);
        Vec3f off(-F(F32, p, 0x54) * pull * u1, -F(F32, p, 0x58) * pull * u1, -F(F32, p, 0x5c) * pull * u1);
        int j = 0;
        int cnt = F(S32, p, 0x80);
        if (j < cnt) {
            do {
                float ang = lbl_80406F6C / (float)cnt * (float)j;
                int vi = j + si * cnt;
                float ph;
                if (F(S32, p, 0x9c) == 0) ph = t;
                else ph = F(GP(F32), p, 0xa4)[vi];
                float rs = fn_8018D424(ang);
                float rc = fn_8018D25C(ang);
                Vec3f pt(rs * t, rc * t, 0.0f * t);
                Vec3f up(0.0f, 1.0f, 0.0f);
                Vec3f dir(F(F32, p, 0x54), F(F32, p, 0x58), F(F32, p, 0x5c));
                Vec3f side(up.y * dir.z - dir.y * up.z, dir.x * up.z - up.x * dir.z, up.x * dir.y - dir.x * up.y);
                side.Normalize();
                Vec3f up2(dir.y * side.z - side.y * dir.z, side.x * dir.z - dir.x * side.z, dir.x * side.y - side.x * dir.y);
                up2.Normalize();
                PORT_TEMP0(M44, B);
                PORT_TEMP0(M44, P);
                M44 S;
                B.m[0] = side.x; B.m[1] = side.y; B.m[2] = side.z; B.m[3] = 0.0f;
                B.m[4] = up2.x; B.m[5] = up2.y; B.m[6] = up2.z; B.m[7] = 0.0f;
                B.m[8] = dir.x; B.m[9] = dir.y; B.m[10] = dir.z; B.m[11] = 0.0f;
                B.m[12] = 0.0f; B.m[13] = 0.0f; B.m[14] = 0.0f; B.m[15] = 1.0f;
                for (k = 0; k < 16; k++) S.m[k] = 0.0f;
                S.m[0] = 1.0f; S.m[5] = F(F32, p, 0x88); S.m[10] = 1.0f; S.m[15] = 1.0f;
                for (k = 0; k < 3; k++) {
                    P.m[k * 4 + 0] = B.m[k * 4 + 0] * S.m[0] + B.m[k * 4 + 1] * S.m[4] + B.m[k * 4 + 2] * S.m[8];
                    P.m[k * 4 + 1] = B.m[k * 4 + 0] * S.m[1] + B.m[k * 4 + 1] * S.m[5] + B.m[k * 4 + 2] * S.m[9];
                    P.m[k * 4 + 2] = B.m[k * 4 + 0] * S.m[2] + B.m[k * 4 + 1] * S.m[6] + B.m[k * 4 + 2] * S.m[10];
                    P.m[k * 4 + 3] = 0.0f;
                }
                P.m[12] = S.m[12]; P.m[13] = S.m[13]; P.m[14] = S.m[14]; P.m[15] = 1.0f;
                fn_8000FBA0(&B, &P);
                Vec3f w;
                if (si != F(S32, p, 0x84)) {
                    Vec3f r;
                    Xf(&r, pt.x, pt.y, pt.z, &R);
                    Xf(&w, r.x, r.y, r.z, &B);
                } else {
                    Xf(&w, pt.x, pt.y, pt.z, &B);
                }
                Vec3f pos(F(F32, p, 0x48) + w.x + off.x, F(F32, p, 0x4c) + w.y + off.y, F(F32, p, 0x50) + w.z + off.z);
                char* desc = F(GP(char), F(GP(char), p, 0xac), 0);
                char* vtx = F(GP(char), desc, 0x2c) + vi * F(S32, desc, 0x24);
                float ax = F(F32, p, 0x54) * fade, ay = F(F32, p, 0x58) * fade, az = F(F32, p, 0x5c) * fade;
                float in2 = F(F32, p, 0x7c);
                Vec3f push(ax * in2, ay * in2, az * in2);
                char* wv = F(GP(char), p, 0x94);
                float phs = ph * F(F32, p, 0x98);
                float tm = F(F32, p, 0x78);
                float val;
                switch (F(S32, wv, 0)) {
                case 1:
                    val = F(F32, wv, 8) * fn_8018D424(tm * F(F32, wv, 4) + phs);
                    break;
                case 2:
                    val = F(F32, wv, 8) * fn_8018D25C(tm * F(F32, wv, 4) + phs);
                    break;
                case 3: {
                    float m = fn_8018C698(tm * F(F32, wv, 4) + phs, F(F32, wv, 4));
                    val = F(F32, wv, 8) * fn_802F4430(lbl_803E3BFC, m, F(F32, wv, 4));
                    break;
                }
                case 4: {
                    float m = fn_8018C698(tm + phs, 1.0f);
                    int ix = (int)(m * F(F32, wv, 0x10) + 0.5f);
                    val = F(F32, wv, 8) * F(GP(F32), wv, 0xc)[ix];
                    break;
                }
                case 5: {
                    float m = fn_8018C698(tm + phs, 1.0f);
                    float x = m * F(F32, wv, 0x10);
                    float fl = fn_8018D35C(x);
                    float ce = fn_8018D35C(x + 1.0f);
                    int i0 = (int)fl;
                    int i1 = (int)ce;
                    float a = F(GP(F32), wv, 0xc)[i0];
                    float b = F(GP(F32), wv, 0xc)[i1];
                    val = F(F32, wv, 8) * ((b - a) * (x - fl) + a);
                    break;
                }
                default:
                    val = 0.0f;
                    break;
                }
                Vec3f vp = pos + push * val;
                F(F32, vtx, 0) = vp.x;
                F(F32, vtx, 8) = vp.z;
                F(F32, vtx, 4) = vp.y;
                desc = F(GP(char), F(GP(char), p, 0xac), 0);
                F(U32, F(GP(char), desc, 0x2c), vi * F(S32, desc, 0x24) + F(S32, desc, 0x38)) = col;
                Vec3f w2;
                Xf(&w2, pt.x, pt.y, pt.z, &B);
                float px = F(F32, p, 0x48) + w2.x, py = F(F32, p, 0x4c) + w2.y, pz = F(F32, p, 0x50) + w2.z;
                float sx = px * X.m[0] + py * X.m[4] + pz * X.m[8] + X.m[12];
                float sy = px * X.m[1] + py * X.m[5] + pz * X.m[9] + X.m[13];
                float sw = px * X.m[3] + py * X.m[7] + pz * X.m[11] + X.m[15];
                float inv = 0.5f / sw;
                Vec3f sc = Vec3f(sx, sy, 0.0f) * inv + Vec3f(0.5f, 0.5f, 0.5f);
                float tu = sc.x;
                float tv = sc.y;
                float U, V;
                if (!(tu >= 0.0f)) U = 0.0f;
                else { U = tu; if (!(tu <= 1.0f)) U = 1.0f; }
                V = 0.0f;
                if (!(tv < 0.0f)) { V = tv; if (!(tv <= 1.0f)) V = 1.0f; }
                j++;
                desc = F(GP(char), F(GP(char), p, 0xac), 0);
                char* uv = F(GP(char), desc, 0x2c) + (vi * F(S32, desc, 0x24) + F(S32, desc, 0x44));
                F(F32, uv, 0) = U;
                F(F32, uv, 4) = V;
                cnt = F(S32, p, 0x80);
            } while (j < cnt);
        }
        si++;
        t = tnext;
    } while (si < F(S32, p, 0x84) + 1);
done:
    fn_802C0E3C(F(GP(char), p, 0xac));
}
// ppcdiff-run: PPC_POKE=a1+0x84=2,a1+0x80=3
// ppcdiff-run: PPC_POKE=a1+0x84=4,a1+0x80=2,a1+0x8c=0x3f000000,a1+0x90=0x3f800000,0x8040610C=0,0x80406110=0,0x803D6BF0=0,a1+0xf8=0
// ppcdiff-run: PPC_POKE=a1+0x84=4,a1+0x80=2,a1+0x8c=0x3f000000,a1+0x90=0x3f800000,0x8040610C=1,0x80406110=1,0x803D6BF0=1,a1+0x9c=1,a1+0xa4=0x91520000
// ppcdiff-run: PPC_POKE=a1+0x84=0,a1+0x80=2
// ppcdiff-run: PPC_POKE=a1+0x84=-1,a1+0x80=2
// ppcdiff-run: PPC_POKE=a1+0x84=1,a1+0x80=0
// ppcdiff-sweep: poke=0x91500000 PPC_POKE=a1+0x84=3,a1+0x80=2,a1+0x8c=0x3f000000,a1+0x90=0x3f800000,a1+0x94=0x91500000,0x9150000c=0x91510000,a1+0x9c=0
