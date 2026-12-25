// ppcdiff-run: --sane PPC_RET=fn_801BB95C=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801BB95C=0x92000000
#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <new>
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned int);
inline void* operator new(unsigned int, void* p) { return p; }
#endif
extern "C" {
int fn_80092B50(void*, char*);            // base object constructor (type id)
extern char lbl_803C5E8C[];               // creature type id
extern char lbl_80368930[], lbl_80368888[], lbl_80368868[], lbl_80368798[];   // vtables of the creature class and its bases
}
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    Array(int n, int clear = 0) {
        data = PORT_NEW_ARR(T, n);
        count = 0;
        cap = n;
        grow = n;
        clearOnFree = clear;
        f14 = clear;
    }
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Handle { S32 v; Handle() {} };
struct Base {
    char p0[0x30];
    GP(char) vt30;
    char p34[0x190 - 0x34];
    GP(char) vt190;
    char p194[0x1ac - 0x194];
    GP(char) vt1ac;
    char p1b0[0x4ac - 0x1b0];
    GP(char) vt4ac;
    char p4b0[0x7c8 - 0x4b0];
    Base(char* id) { fn_80092B50(this, id); vt190 = lbl_80368888; vt1ac = lbl_80368868; vt4ac = lbl_80368798; vt30 = lbl_80368930; }
};
struct Creature : Base {
    Array<GP(char)> f7c8;
    char p7e0[0x7ec - 0x7e0];
    char f7ec[0x32];
    char p81e[2];
    S32 f820;
    char p824[0x8a8 - 0x824];
    char f8a8[0x32];
    char p8da[0x8e8 - 0x8da];
    S32 f8e8, f8ec;
    char p8f0[0x904 - 0x8f0];
    S32 f904;
    char p908[0x990 - 0x908];
    Handle trail[5];
    Handle trail2[5];
    char p9b8[0xa1c - 0x9b8];
    S32 fa1c;
    char pa20[0xa2c - 0xa20];
    F32 fa2c;
    char pa30[0xa38 - 0xa30];
    char fa38[0x40];
    S32 fa78, fa7c;
    char pa80[0xa9c - 0xa80];
    Vec3f fa9c;
    char paa8[0xac8 - 0xaa8];
    S32 fac8, facc, fad0;
    char pad4[0xae0 - 0xad4];
    Creature() : Base(lbl_803C5E8C), f7c8(8) {
        fac8 = 0;
        f8e8 = 0;
        f8ec = 0;
        fa7c = 0;
        fa78 = 0;
        facc = 0;
        fad0 = 0;
        char* hit = fa38;
        Zero(fa9c);
        memset(hit, 0, 0x40);
        memset(f7ec, 0, 0x32);
        memset(f8a8, 0, 0x32);
        fa2c = 0.0f;
        f820 = 0;
        f904 = 0;
        fa1c = 0;
    }
};
// Constructor of the creature class (vtables of the four bases, the member array at +0x7c8 with 8 slots,
// two 5-element member arrays with empty constructors, the state fields zeroed).
extern "C" void* fn_800B2608(void* o) { return new (o) Creature; }
