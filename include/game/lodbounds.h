#ifndef GAME_LODBOUNDS_H
#define GAME_LODBOUNDS_H
// World bounds of a visual object (copied from fn_802EAE90): obj+0x10 is the 4x4 transform (rows), obj+0x78 the visual data.
// Flag bit 0x20 of obj[1] lets the visual refresh itself (vtable slot 3); otherwise the level-of-detail sphere
// (centre at +4, picked by the distance fields at +8/+0xc when flag 4 of obj[2] is set) is transformed into the box at obj+0x60 / +0x6c
// around the centre stored at obj+0x50 (radius obj+0x5c). Needs the F() field macro, game/fcmp.h and port/types.h.
struct Visual { virtual void s0(); virtual void s1(); virtual void s2(); virtual void Refresh(char*); };
struct V3b { float x, y, z; };
static inline void BoundsFromLod(char* obj, float zero) {
    float* T = (float*)(obj + 0x10);
    if (F(unsigned char, obj, 1) & 0x20) {
        ((Visual*)F(char*, obj, 0x78))->Refresh(obj);
    } else {
        char* lod;
        char* v = F(char*, obj, 0x78);
        if (!(F(unsigned short, obj, 2) & 4)) {
            lod = v;
        } else {
            if (!OGe(zero, F(float, v, 8))) lod = F(char*, v, 0);
            else if (!OGe(zero, F(float, v, 0xc))) lod = F(char*, v, 4);
            else lod = F(char*, v, 8);
        }
        if (lod) {
            float cx = F(float, lod, 4), cy = F(float, lod, 8), cz = F(float, lod, 0xc);
            V3b p;
            p.x = (cz * T[8] + (cx * T[0] + cy * T[4])) + T[12];
            p.y = (cz * T[9] + (cx * T[1] + cy * T[5])) + T[13];
            p.z = (cz * T[10] + (cx * T[2] + cy * T[6])) + T[14];
            F(V3b, obj, 0x50) = p;
            float r = F(float, obj, 0x5c);
            V3b lo;
            lo.y = F(float, obj, 0x54) - r;
            lo.x = F(float, obj, 0x50) - r;
            lo.z = F(float, obj, 0x58) - r;
            F(V3b, obj, 0x60) = lo;
            V3b hi;
            r = F(float, obj, 0x5c);
            hi.x = F(float, obj, 0x50) + r;
            hi.z = F(float, obj, 0x58) + r;
            hi.y = F(float, obj, 0x54) + r;
            F(V3b, obj, 0x6c) = hi;
        }
    }
}
#endif
