#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=0,0x92506364=0x92520000,0x803C5D1C=0,0x803C5D20=0,0x803C5D4C=0,0x803C5D50=0,0x92520014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222 PPC_RETSEQ=fn_801D5FBC=0x92500000/0x92520000/0x92500000 PPC_RET=fn_8013D230=1
// ppcdiff-run: PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=0,0x92506364=0x92520000,0x803C5D1C=0,0x803C5D20=0,0x803C5D4C=0,0x803C5D50=0,0x92520014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x803C5D4C=1 PPC_RETSEQ=fn_801D5FBC=0x92500000/0x92520000/0x92500000 PPC_RET=fn_8013D230=1
// ppcdiff-run: PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=0,0x92506364=0x92520000,0x803C5D1C=0,0x803C5D20=0,0x803C5D4C=0,0x803C5D50=0,0x92520014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222 PPC_RETSEQ=fn_801D5FBC=0x92500000/0x92520000/0x92500000 PPC_RET=fn_8013D230=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0,0x9250036c=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0x40000000,0x9250036c=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0x47000000,0x9250036c=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0xc7000000,0x9250036c=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0x7fc00000,0x9250036c=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0x3f000000,0x9250036c=0x40000000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3,0x925002a4=0x40000000,0x9250036c=0x3f000000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_8013D230=1 PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=8,0x92506364=0x92500000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_8013D230=1 PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=0,0x92506364=0x92500000,0x803C5D1C=0,0x803C5D20=0,0x803C5D4C=0,0x803C5D50=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_8013D230=1 PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=0,0x92506364=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_8013D230=1 PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000,0x92610134=8,0x92506364=0 PPC_RETSEQ=fn_801D5FBC=0x92500000/0x92520000/0x92500000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_8013D230=0 PPC_POKE=0x9250032c=0xb,0x92500438=0x92600000,0x92600638=0x92610000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x9250032c=3 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5D1C[], lbl_803C5D4C[];
extern float lbl_803467D8[], lbl_803467DC[], lbl_803467E0[], lbl_803467E4[], lbl_803467E8[];
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F88;  // pi, 2pi, deg->rad
int fn_8013D230(void*);
}

static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct Mover {
    char pad[0x30];
    virtual void Halt_pad0();
    virtual void Halt_pad1();
    virtual void Halt_pad2();
    virtual void Halt_pad3();
    virtual void Halt_pad4();
    virtual void Halt_pad5();
    virtual void Halt_pad6();
    virtual void Halt_pad7();
    virtual void Halt_pad8();
    virtual void Halt_pad9();
    virtual void Halt_pad10();
    virtual void Halt_pad11();
    virtual void Halt_pad12();
    virtual void Halt_pad13();
    virtual void Halt_pad14();
    virtual void Halt_pad15();
    virtual void Halt_pad16();
    virtual void Halt();
};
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
// reference object's heading - 90 deg by more than 45 deg. Releases a grabbed lbl_803C5D4C
// target.
extern "C" void fn_80019DC4(char* a, void* b) {
    char* p = fn_801D5FBC(a, b, 0);
    char* t = fn_801D5FBC(a, b, 1);
    char* x = fn_801D5FBC(a, b, 0);
    if (F(int, p, 0x32c) == 0xb) {
        GP(char)* arr = (GP(char)*)(p + 0x40c);
        if (fn_8013D230(arr[F(int, p, 0x32c)]) == 1) {
            if (F(unsigned, F(char*, arr[F(int, p, 0x32c)], 0x638), 0x134) & 8) {
                if (F(char*, p, 0x6364) == t) goto yes;
                if (p != t) goto no;
                goto yes;
            }
            if (p == t) goto yes;
            if (F(char*, p, 0x6364) == t && IsType(t, lbl_803C5D1C)) {
                Vec3f zero(lbl_803467D8[0], lbl_803467D8[0], lbl_803467D8[0]);
                if (IsType(t, lbl_803C5D4C)) {
                    F(Vec3f, t, 0x64) = zero;
                    ((MoverB*)t)->Stop();
                    ((MoverB*)t)->Halt();
                    F(unsigned, F(char*, arr[F(int, p, 0x32c)], 0x638), 0x134) &= ~0x10;
                }
            }
        }
    }
    if (p != t) goto no;
    {
        float deg = lbl_80406F88;
        float d = F(float, x, 0x2a4) + deg * lbl_803467DC[0] - F(float, p, 0x36c);
        if (d > lbl_803467E0[0] || !(d >= lbl_803467E4[0])) d = lbl_803467D8[0];
        float pi = lbl_80406F68;
        while (d < -pi) d += lbl_80406F6C;
        while (d > pi) d -= lbl_80406F6C;
        if (fabsf(d) <= deg * lbl_803467E8[0]) goto no2;
    }
yes:
    fn_802AB564(a, b, 1);
    return;
no2:
    fn_802AB564(a, b, 0);
    return;
no:
    fn_802AB564(a, b, 0);
}
