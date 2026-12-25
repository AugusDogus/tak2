extern "C" {
extern char lbl_80381884[];
extern float lbl_803818B8[];
extern float lbl_803818BC[];
float fn_8025BC9C(void*);
void DebugPrintf(const char*, ...);
int fn_802605D0(void*, float);
}
inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" int Audio__SetMasterDialogVolume(char* o, float v)
{
    if (v != fn_8025BC9C(o)) DebugPrintf(lbl_80381884, fn_8025BC9C(o), v);
    return fn_802605D0(o + 0xcc, Clamp(v, lbl_803818B8[0], lbl_803818BC[0]));
}
