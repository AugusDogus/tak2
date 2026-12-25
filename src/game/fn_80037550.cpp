#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Quat { F32 x, y, z, w; };
struct LightMgr {
    char pad[0x30];
    S32 enabled;                    // +0x30
    S32 pad2;
    S32 ambient;                    // +0x38
    bool AmbientOn() {
        bool r = false;
        if (enabled && ambient) r = true;
        return r;
    }
};
struct LightDesc {
    S32 kind;
    Vec3f pos;
    char pad[0x8];
    Vec3f color;
    char pad2[0x10];
};
extern "C" {
extern LightMgr lbl_803D617C;
int fn_8003A998(char*);
int fn_8003A0A0(char*);
int fn_8003A27C(char*);
int fn_8003A328(char*);
int fn_8003A498(char*);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void fn_80039F18(char*);
void fn_8028B0F4(void);
void fn_8028B144(void);
void SceneLights__SetAmbientColor(Vec3f*);               // set ambient colour
void* fn_8028AD28(LightDesc*);          // create light in a1=9f
int fn_8028AE7C(void*, Vec3f*);        // light position
int fn_8028AF88(void*, Vec3f*);        // light colour
int memcmp(const void*, const void*, int);   // memcmp
}


// Command type 7 (light) per-frame update: on first run set up the light (ambient, point 5 or
// spot 3 by flags 0x3800), run the due script commands, then push position/colour changes.
extern "C" int fn_80037550(char* p, float t) {
    if (!(F(unsigned, p, 0x130) & 0x8000)) {
        F(unsigned, p, 0x130) |= 0x8000;
        if (lbl_803D617C.AmbientOn()) lbl_803D617C.ambient = 0;
        if ((F(unsigned, p, 0x130) & 0x800) && !(F(unsigned, F(char*, p, 0x8), 0x4c) & 0x40)) {
            fn_8028B0F4();
            F(unsigned, F(char*, p, 0x8), 0x4c) |= 0x40;
            SceneLights__SetAmbientColor(&F(Vec3f, p, 0xc8));
        }
        if ((F(unsigned, p, 0x130) & 0x1000) && !(F(unsigned, F(char*, p, 0x8), 0x4c) & 0x80)) {
            fn_8028B144();
            F(unsigned, F(char*, p, 0x8), 0x4c) |= 0x80;
        }
        switch (F(unsigned, p, 0x130) & 0x3800) {
        case 0x800:
            SceneLights__SetAmbientColor(&F(Vec3f, p, 0xc8));
            break;
        case 0x1000: {
            fn_80039F18(p);
            LightDesc d;
            d.pos = F(Vec3f, p, 0x68);
            d.color = F(Vec3f, p, 0xc8);
            d.kind = 5;
            F(void*, p, 0x3c) = fn_8028AD28(&d);
            break;
        }
        case 0x2000: {
            LightDesc d;
            d.pos = F(Vec3f, p, 0x68);
            d.color = F(Vec3f, p, 0xc8);
            d.kind = 3;
            F(void*, p, 0x3c) = fn_8028AD28(&d);
            break;
        }
        }
    }
    Vec3f oldPos = F(Vec3f, p, 0x68);
    Quat oldRot = F(Quat, p, 0x74);
    Vec3f oldCol = F(Vec3f, p, 0xc8);
    if (!(F(float, p, 0x114) > t)) {
        do {
            if (!fn_8003A998(p)) return 0;
            switch (F(int, p, 0x20c)) {
            case 6:
                if (!fn_8003A27C(p)) return 0;
                break;
            case 8:
                if (!fn_8003A328(p)) return 0;
                break;
            case 10:
            case 11:
                break;
            case 14:
                if (!fn_8003A498(p)) return 0;
                break;
            case 5:
                if (!fn_8003A0A0(p)) return 0;
                break;
            default:
                fn_80038370(p);
                return 0;
            }
            if (!fn_80038530(p)) return 0;
        } while (F(float, p, 0x114) <= t);
    }
    fn_80039688(p, t);
    bool moved = memcmp(&F(Vec3f, p, 0x68), &oldPos, 0xc) != 0;
    bool changed = moved;
    changed |= memcmp(&F(Quat, p, 0x74), &oldRot, 0x10) != 0;
    changed |= memcmp(&F(Vec3f, p, 0xc8), &oldCol, 0xc) != 0;
    if (changed) {
        switch (F(unsigned, p, 0x130) & 0x3800) {
        case 0x800:
            SceneLights__SetAmbientColor(&F(Vec3f, p, 0xc8));
            break;
        case 0x1000:
            fn_80039F18(p);
            fn_8028AE7C(F(void*, p, 0x3c), &F(Vec3f, p, 0x68));
            fn_8028AF88(F(void*, p, 0x3c), &F(Vec3f, p, 0xc8));
            break;
        case 0x2000:
            fn_8028AE7C(F(void*, p, 0x3c), &F(Vec3f, p, 0x68));
            fn_8028AF88(F(void*, p, 0x3c), &F(Vec3f, p, 0xc8));
            break;
        }
    }
    return 1;
}
