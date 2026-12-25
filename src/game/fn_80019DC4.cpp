#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
struct TypeId { U32 value, mask; };
extern TypeId kClass_Simple[], kClass_Mover[];
extern float lbl_803467D8[], lbl_803467DC[], lbl_803467E0[], lbl_803467E4[], lbl_803467E8[];
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F88;  // pi, 2pi, deg->rad
int fn_8013D230(void*);
}

static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct Items { GP(char) v[24]; char* Get(int i) { return v[i]; } };
struct MoverB {
    char pad[0x30];
    virtual void Halt_pad0(); virtual void Halt_pad1(); virtual void Halt_pad2(); virtual void Halt_pad3();
    virtual void Halt_pad4(); virtual void Halt_pad5(); virtual void Halt_pad6(); virtual void Halt_pad7();
    virtual void Halt_pad8(); virtual void Halt_pad9(); virtual void Halt_pad10(); virtual void Halt_pad11();
    virtual void Halt_pad12(); virtual void Halt_pad13(); virtual void Halt_pad14(); virtual void Halt_pad15();
    virtual void Halt_pad16(); virtual void Halt();          // +0x90
    virtual void P0(); virtual void P1();
    virtual void Stop();                                     // +0xa8
};

// Script (player, target, ref): 1 if the player (in state 0xb with an active item) is holding /
// grabbing the target, or the target is the player and the player's heading differs from the
// reference object's heading - 90 deg by more than 45 deg. Releases a grabbed kClass_Mover
// target.
extern "C" void Avatar__IsRoamSheep(char* a, void* b) {
    char* p = ts_PopActor(a, b, 0);
    char* t = ts_PopActor(a, b, 1);
    char* x = ts_PopActor(a, b, 0);
    if (F(int, p, 0x32c) == 0xb) {
        Items* it = (Items*)(p + 0x40c);
        if (fn_8013D230(it->Get(F(int, p, 0x32c))) == 1) {
            if (F(unsigned, F(char*, it->Get(F(int, p, 0x32c)), 0x638), 0x134) & 8) {
                if (F(char*, p, 0x6364) == t || p == t) {
                    ts_PushInt(a, b, 1);
                    return;
                }
            } else if (p == t) {
                ts_PushInt(a, b, 1);
                return;
            } else if (F(char*, p, 0x6364) == t && IsType(t, kClass_Simple)) {
                Vec3f zero(lbl_803467D8[0], lbl_803467D8[0], lbl_803467D8[0]);
                if (IsType(t, kClass_Mover)) {
                    F(Vec3f, t, 0x64) = zero;
                    ((MoverB*)t)->Stop();
                    ((MoverB*)t)->Halt();
                    F(unsigned, F(char*, it->Get(F(int, p, 0x32c)), 0x638), 0x134) &= ~0x10;
                }
            }
        }
    }
    if (p == t) {
        float d = F(float, x, 0x2a4) + lbl_80406F88 * lbl_803467DC[0] - F(float, p, 0x36c);
        if (d > lbl_803467E0[0] || !(d >= lbl_803467E4[0])) d = lbl_803467D8[0];
        while (d < -lbl_80406F68) d += lbl_80406F6C;
        while (d > lbl_80406F68) d -= lbl_80406F6C;
        if (!(fabsf(d) <= lbl_80406F88 * lbl_803467E8[0])) ts_PushInt(a, b, 1);
        else ts_PushInt(a, b, 0);
    } else {
        ts_PushInt(a, b, 0);
    }
}
