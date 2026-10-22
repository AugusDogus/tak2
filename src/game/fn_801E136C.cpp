extern "C" {
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" void fn_801E136C(void* o, void* idx)
{
    float a0 = fn_802AB6B8(o, idx);
    float a1 = fn_802AB6B8(o, idx);
    float a2 = fn_802AB6B8(o, idx);
    float a3 = fn_802AB6B8(o, idx);
    float a4 = fn_802AB6B8(o, idx);
    float a5 = fn_802AB6B8(o, idx);
    float sA = fn_8018D424(a2);
    float cA = fn_8018D25C(a2);
    float sB = fn_8018D424(a1);
    float cB = fn_8018D25C(a1);
    float sC = fn_8018D424(a0);
    float cC = fn_8018D25C(a0);
    float m00 = cB * cC;
    float m01 = sC;
    float m02 = -sB * cC;
    float m10 = -cA * cB * sC + sA * sB;
    float m11 = cA * cC;
    float m12 = cA * sB * sC + sA * cB;
    float m20 = sA * cB * sC + cA * sB;
    float m21 = -sA * cC;
    float m22 = -sA * sB * sC + cA * cB;
    float x = a5 * m00 + a4 * m10 + a3 * m20;
    float y = a5 * m01 + a4 * m11 + a3 * m21;
    float z = a5 * m02 + a4 * m12 + a3 * m22;
    fn_802AB5A4(o, idx, x);
    fn_802AB5A4(o, idx, y);
    fn_802AB5A4(o, idx, z);
}
