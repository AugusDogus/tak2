#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
int ts_GetVarInt(void*, void*, const char*);
float ScriptGetVariableFloat(void*, void*, const char*);
void ts_SetVarInt(void*, void*, const char*, int);
void ts_SetVarFloat(void*, void*, const char*, float);
void ts_PushFloat(void*, void*, float);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);
Vec3f fn_8023BF5C(void* actor, int node);
void fn_8000BC5C(void*);
float fn_8000BD2C(Vec3f*, Vec3f*, Vec3f*, float, float);
void fn_8000BFD8(void*, Vec3f*, Vec3f*);
}
struct Anim {
    char pad[0xc];
    virtual void Play_pad0();
    virtual void Play(const char*);
};

// Script: carry beam state machine (same script variables as Frog__WatchFlea); the beam end moves
// from the hand to the anchor at +0x380 and back. Returns a 0/1 "close to arg0" value.
extern "C" void Frog__Grindline(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    int writeBeam = 0;
    char* self = F(char*, a, 0xc8);
    int state = ts_GetVarInt(a, b, "nCodeState");
    int drawBeam = 0;
    unsigned char hand = 0xff;
    int old = state;
    float out = 0.0f;
    Vec3f cur;
    Vec3f hp;
    if (F(int, self, 0x25c)) {
        Vec3f* c = &cur;
        cur.x = ScriptGetVariableFloat(a, b, "fTargetX");
        c->y = ScriptGetVariableFloat(a, b, "fTargetY");
        c->z = ScriptGetVariableFloat(a, b, "fTargetZ");
        CActor_GetBoneMatrix(self, "tongue", &hand);
        hp = fn_8023BF5C(self, hand);
        Vec3f d = cur - hp;
        sqrtf((d * d).Ref().Sum());   // length computed, unused (as in the original)
    }
    switch (state) {
    case 0:
        if (!F(int, self, 0x25c)) {
            state = 1;
        } else {
            F(Anim*, self, 0xa8)->Play("tongue_whip");
            state = 2;
            fn_8000BC5C(self);
        }
        break;
    case 1: {
        Vec3f d = F(Vec3f, self, 0x34) - F(Vec3f, o, 0x34);
        if (!((d * d).Ref().Sum() <= 25.0f)) {
            if (F(int, self, 0x25c)) state = 3; else state = 4;
        } else {
            out = 0.1f;
        }
        if (F(int, self, 0x25c)) drawBeam = 1;
        break;
    }
    case 2: {
        Vec3f* anchor = &F(Vec3f, self, 0x380);
        writeBeam = 1;
        drawBeam = 1;
        Vec3f d = *anchor - hp;
        float dist = sqrtf((d * d).Ref().Sum());
        if (!(fn_8000BD2C(&hp, &cur, anchor, 50.0f, dist) < dist)) state = 1;
        break;
    }
    case 3:
        writeBeam = 1;
        {
            float step = fn_8000BD2C(&hp, &cur, &cur, -50.0f, 0.1f);
            drawBeam = 1;
            if (!(step > 0.1f)) state = 4;
        }
        break;
    default:
        state = 4;
    }
    if (drawBeam) fn_8000BFD8(self, &hp, &cur);
    if (state != old) ts_SetVarInt(a, b, "nCodeState", state);
    if (writeBeam) {
        Vec3f* c = &cur;
        ts_SetVarFloat(a, b, "fTargetX", cur.x);
        ts_SetVarFloat(a, b, "fTargetY", c->y);
        ts_SetVarFloat(a, b, "fTargetZ", c->z);
    }
    ts_PushFloat(a, b, out);
}
