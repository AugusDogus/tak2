#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char gEvents[];
char* ts_PopInt(void*, void*);
int ts_GetVarInt(void*, void*, const char*);         // script variable (int)
float ScriptGetVariableFloat(void*, void*, const char*);       // script variable (float)
void ts_SetVarInt(void*, void*, const char*, int);
void ts_SetVarFloat(void*, void*, const char*, float);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);   // out a3=1
Vec3f fn_8023BF5C(void* actor, int node);
void CEventDispatcher_Send(void*, int, int, void*, void*);
void fn_8000BC5C(void*);
float fn_8000BD2C(Vec3f*, Vec3f*, Vec3f*, float, float);
void fn_8000BFD8(void*, Vec3f*, Vec3f*);
}
struct Anim {
    char pad[0xc];
    virtual void Play_pad0();
    virtual void Play(const char*);
};
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline int Is(char* o, int k) { return F(int, o, 0x1fc) == k; }
static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }

// Script: grab beam state machine (states 0..4 in script variable lbl_80345AA0, beam end in
// variables bx/by/bz). Beam goes from the caller's hand node towards object arg0 and back.
// Returns a 0..1 strength (when out of reach) and whether the grab is ready.
extern "C" void Frog__WatchFlea(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f* target = 0;              // never read, as in the original
    if (o) target = &Pos(o);
    int state = ts_GetVarInt(a, b, "nCodeState");
    int old = state;
    float dist = 3.39e38f;
    unsigned char hand = 0xff;
    if (o) {
        CActor_GetBoneMatrix(self, "tongue", &hand);
        Vec3f d = Pos(o) - fn_8023BF5C(self, hand);
        dist = d.Length();
    }
    Vec3f cur;
    Vec3f hp;
    float strength = 0.0f;
    int ready = 0;
    int writeBeam = 0;
    int drawBeam = 0;
    if (state == 2 || state == 3) {
        cur.x = ScriptGetVariableFloat(a, b, "fTargetX");
        cur.y = ScriptGetVariableFloat(a, b, "fTargetY");
        cur.z = ScriptGetVariableFloat(a, b, "fTargetZ");
        if (hand == 0xff) CActor_GetBoneMatrix(self, "tongue", &hand);
        hp = fn_8023BF5C(self, hand);
    }
    switch (state) {
    case 0:
        state = 1;
    case 1:
        if (o && (Is(o, 0x18) || Is(o, 0x17) || Is(o, 0x98))) dist = Min(dist, 4.0f);
        if (!(dist >= 50.0)) {
            if (!(dist > 4.0f)) {
                // in reach: start the beam
                F(Anim*, self, 0xa8)->Play("tongue_whip");
                state = 2;
                if (F(int, o, 0x1fc) == 0x1d) CEventDispatcher_Send(gEvents, 0x80155, 0, self, 0);
                hp = fn_8023BF5C(self, hand);
                Vec3f d = Pos(o) - cur;
                d.Normalize();
                d *= 0.1f;
                cur = hp + d;
                writeBeam = 1;
                fn_8000BC5C(self);
                if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x800000)) ready = 1;
            } else if (!(dist >= 15.0f)) {
                if (!(F(unsigned, F(char*, self, 0x80), 0x104) & 0x800000)) ready = 1;
            } else {
                strength = (dist - 15.0f) * 2.0f / 35.0f;
                strength = Max(strength, 0.0f);
            }
        } else {
            state = 4;
        }
        break;
    case 2: {
        Vec3f* h = &hp;
        Vec3f* c = &cur;
        Vec3f* to = o ? &Pos(o) : c;
        float step = fn_8000BD2C(h, c, to, 50.0f, Min(dist, 4.0f));
        writeBeam = 1;
        drawBeam = 1;
        if (!(step < dist)) {
            if (F(int, o, 0x1fc) == 0x1d) CEventDispatcher_Send(gEvents, 0x100bd, 0, self, 0);
            else CEventDispatcher_Send(gEvents, 0x2000d, 0, self, o ? o + 0x194 : 0);
            state = 3;
        } else if (!(step < 4.0)) {
            state = 3;
        }
        break;
    }
    case 3:
        writeBeam = 1;
        {
            float step = fn_8000BD2C(&hp, &cur, &cur, -25.0f, 0.1f);
            drawBeam = 1;
            if (!(step > 0.1f)) {
                F(Anim*, self, 0xa8)->Play("frog_gulp");
                state = 4;
            }
        }
        break;
    default:
        state = 4;
    }
    if (drawBeam) fn_8000BFD8(self, &hp, &cur);
    if (state != old) ts_SetVarInt(a, b, "nCodeState", state);
    if (writeBeam) {
        ts_SetVarFloat(a, b, "fTargetX", cur.x);
        ts_SetVarFloat(a, b, "fTargetY", cur.y);
        ts_SetVarFloat(a, b, "fTargetZ", cur.z);
    }
    if (state == 4) ready = 0;
    ts_PushFloat(a, b, strength);
    ts_PushInt(a, b, ready);
}
