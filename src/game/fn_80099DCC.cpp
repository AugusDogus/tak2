// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=1 PPC_POKE=a1+0x5d4=0,a1+0x5d8=0,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=9,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=10,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=11,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0xbf800000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=3,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=10,a1+0x5d8=5,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=2,a1+0x5d8=0,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=0 PPC_POKE=a1+0x5d4=4,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=5,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=0,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=9,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=10,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=11,a1+0x5d8=1,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=40 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0xbf800000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=3,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=10,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=19,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=1 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=2,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=0 PPC_POKE=a1+0x5d4=4,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=19,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=5,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=40 PPC_POKE=a1+0x5d4=0,a1+0x5d8=5,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=9,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=10,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=11,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=18,0x803A0A94=0xbf800000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=3,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=2,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=0 PPC_POKE=a1+0x5d4=10,a1+0x5d8=2,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=1 PPC_POKE=a1+0x5d4=22,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=21,0x803A0A94=0xbf800000,0x92640000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0,fn_801E1E04=5 PPC_POKE=a1+0x5d4=2,a1+0x5d8=9,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=1,fn_801E1E58=0x92640000,fn_801E1E04=5 PPC_POKE=a1+0x5d4=4,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=16,0x803A0A94=0x3f000000,0x92640000=0x41420000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801E4564=0,fn_801E1E58=0x92640000,fn_801E1E04=0 PPC_POKE=a1+0x5d4=5,a1+0x5d8=0xffffffff,a1+0x80=0x92600000,a1+0xa8=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=8,0x803A0A94=0x3f000000,0x92640000=0x41420000
#include "port/types.h"
#include "math/vec.h"
struct Flags {
    U32 v;
    Flags() {}
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator~() const { Flags r(~v); return r; }
    void operator|=(const Flags& o) { v |= o.v; }
    void operator&=(const Flags& o) { v &= o.v; }
};
// Diagonal scale matrix.
struct Mat3 : Mtx33 {
    Mat3(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
struct PickupType {
    S32 f0, type;
    U32 flags;             // 0x08
    GP(char) emitter;      // 0x0c
    S32 f10;
    GP(char) sound;        // 0x14
    S32 f18, f1c;
    F32 radius;            // 0x20
    S32 f24, f28;
    S32 modelSet;          // 0x2c
    F32 f30, f34, f38, f3c;
    Vec3f scale;           // 0x40
    S32 f4c, f50, f54;
    F32 respawn;           // 0x58
    S32 f5c;
};
struct Voice {
    char p0[0xc];
    virtual void V0();
    virtual void Play(const char* name);
};
struct Inst { U8 b0, b1; U16 flags; };
struct ModelInfo { char p0[0x18]; F32 lift; };
struct Pickup {
    char p0[0x10];
    Flags flags;           // 0x10
    char p14[0x20];
    Vec3f pos;             // 0x34
    Mtx33 rot;             // 0x40
    char p64[0x1c];
    GP(Inst) inst;         // 0x80
    char p84[0x24];
    GP(Voice) voice;       // 0xa8
    char pac[0x60];
    U32 f10c;
    char p110[0x24];
    Flags collide;         // 0x134
    char p138[0x5c];
    char handle[0x24];     // 0x194
    char name[0x20];       // 0x1b8
    char geoName[0x20];    // 0x1d8
    char p1f8[0x84];
    Vec3f world;           // 0x27c
    Vec3f local;           // 0x288
    char p294[0x30];
    Vec3f scale;           // 0x2c4
    char p2d0[0xc4];
    Vec3f half;            // 0x394
    char p3a0[0x120];
    Vec3f f4c0;
    char p4cc[0x30];
    S32 f4fc;
    char p500[0x90];
    F32 f590;
    char p594[0x3c];
    F32 respawn;           // 0x5d0
    S32 type;              // 0x5d4
    S32 typeIndex;         // 0x5d8
    GP(const PickupType) info; // 0x5dc
    S32 f5e0, f5e4, f5e8, f5ec;
    Vec3f home;            // 0x5f0
    S32 f5fc, id, f604, f608;   // 0x5fc
    F32 f60c, f610, f614;
    char p618[0x18];
    F32 f630, f634, f638;
    const Vec3f& Pos() const { return pos; }
    void Xf(Vec3f& d, const Vec3f& v) const { d = v * rot + pos; }
    void Shift(const Vec3f& d)
    {
        local += d * Mat3(scale);
        Xf(world, local);
    }
    const Vec3f& Half() const { return half; }
    float SizeX() const { return Half().x * 2.0f; }
    float SizeY() const { return Half().y * 2.0f; }
    float SizeZ() const { return Half().z * 2.0f; }
};
struct World { S32 f0, level; };
struct Game { char pad0[0x3a0]; GP(World) world; };
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern Flags lbl_80405C0C, lbl_80405BD8, lbl_80405C00, lbl_80405C1C, lbl_80405BDC;   // collision groups
extern S32 lbl_80405F88;                 // random seed
extern GP(Game) lbl_80404F64;            // game globals
extern GP(char) lbl_80405060[2];         // model set names
extern char lbl_803D55F4[];              // parameter file
extern char lbl_803D5340[];              // message hub
extern const PickupType lbl_80358C2C[];      // pickup type table
extern F32 lbl_803A0A94[];               // bob curve (200 samples), built on first use
int fn_801E4564(Pickup*);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);
int fn_801E1E04(char*, const char*, const char*);
void fn_8009A810(Pickup*, char*);
int fn_8009C134(Pickup*, char*);
// strcpy and sprintf are stubbed in the harness: the two name buffers hold whatever the frame had
int fn_8023B764(Pickup* g, const char* a, const char* b, const char* c, int v, int z, int w);   // in a3=16 ign a3=0 a3=1 a3=2 a3=3 a3=4 a3=5 a3=6 a3=7 a3=8 a3=9 a3=10 a3=11 a3=12 a3=13 a3=14 a3=15
char* fn_80190DEC(char*, const char*);    // in a1=16 ign a1=0 a1=1 a1=2 a1=3 a1=4 a1=5 a1=6 a1=7 a1=8 a1=9 a1=10 a1=11 a1=12 a1=13 a1=14 a1=15
int fn_8018E650(char*, const char*, ...);   // in a1=16 a3=16 ign a1=0 a1=1 a1=2 a1=3 a1=4 a1=5 a1=6 a1=7 a1=8 a1=9 a1=10 a1=11 a1=12 a1=13 a1=14 a1=15 a3=0 a3=1 a3=2 a3=3 a3=4 a3=5 a3=6 a3=7 a3=8 a3=9 a3=10 a3=11 a3=12 a3=13 a3=14 a3=15
void fn_8009BD6C(Pickup*, const char*);
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_802066D8(Pickup* o, float f);
int fn_80207D58(Pickup*, const char*, int);
void fn_8009A874(Pickup*, int);
void fn_80205190(Pickup* o, float f);
void fn_802052A4(Pickup* o, float f);
void fn_802053BC(Pickup* o, float f);
void fn_801E4CF0(Pickup* o, float f);
ModelInfo* fn_80276090(Inst*, int);
void fn_802082D8(Pickup* o, Vec3f* p, int n);
void fn_8020B538(Pickup*, float, float);
void fn_8020B614(Pickup*, float);
void fn_8027734C(Inst*, int);
float fn_8018D424(float);                // sin
void fn_8029B57C(Inst* p, int z);
void fn_801CA53C(char*, char*, int);
int fn_8009A760(int);
}
static inline int Level() { return lbl_80404F64->world->level; }
static inline float RespawnTime(int type)
{
    if ((type == 0x16 || type == 11) && (Level() == 2 || Level() == 8 || Level() == 0x15)) return 0.0f;
    int i = fn_8009A760(type);
    return lbl_80358C2C[i].respawn;
}
// Pickup init: collision groups, the "pickup_info" parameters (type, id, emitter, stationary), the type table entry,
// model override for types 9 and 0x16, emitter, size with 10% jitter, model set, scale from the table, optional ground
// offset, shadow and flags, the shared bob curve, and the respawn time. Returns 0 if the base init fails.
extern "C" int fn_80099DCC(Pickup* o)
{
    char* emitter = 0;
    int stationary = 0;
    if (!fn_801E4564(o)) return 0;
    o->collide = lbl_80405C0C;
    o->f604 = 0;
    o->f608 = 0;
    o->f60c = 0.0f;
    o->f638 = 0.0f;
    o->flags |= lbl_80405BD8 | lbl_80405C0C | lbl_80405C00 | lbl_80405C1C;
    o->flags &= ~lbl_80405BDC;
    o->f5e0 = 0;
    o->f5e4 = 0;
    o->f10c |= 0x10000;
    o->f4fc = 0;
    o->id = -1;
    if (o->type == 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, "pickup_info");
        char* s = fn_801E1E58(lbl_803D55F4, "pickup_type", "type");
        if (!s) s = o->name;
        fn_8009A810(o, s);
        unsigned bit = fn_801E1E04(lbl_803D55F4, "pickup_ID", "ID");
        if (bit < 32) o->id = 1 << bit;
        s = fn_801E1E58(lbl_803D55F4, "pickup_ID_String", "ID_String");
        if (s) o->id = fn_8009C134(o, s);
        emitter = fn_801E1E58(lbl_803D55F4, "pickup_emitter", "emitter");
        stationary = fn_801E1E04(lbl_803D55F4, "pickup_stationary", "") == 1;
    }
    if (o->typeIndex != -1) {
        o->info = &lbl_80358C2C[o->typeIndex];
    } else {
        int i;
        o->info = 0;
        for (i = 0; !o->info && lbl_80358C2C[i].type; i++)
            if (lbl_80358C2C[i].type == o->type) o->info = &lbl_80358C2C[i];
        if (!o->info) o->info = &lbl_80358C2C[i];
    }
    o->home = o->Pos();
    o->f4c0 = o->Pos();
    if (o->type == 9) {
        fn_8023B764(o, "environ\\pickups", "ALCMY_Animal.mdb", "ALCMY_Animal.sdb", 0, 0, 0xffff);
    } else if (o->type == 0x16) {
        char file[50];
        char base[50];
        fn_80190DEC(base, o->geoName);
        fn_8018E650(file, "%s.mdb", base);
        fn_8023B764(o, "environ\\Alchemy", file, "", 0, 0, 0xffff);
    }
    o->f5ec = 0;
    if (o->info->flags & 2) {
        if (emitter && *emitter) fn_8009BD6C(o, emitter);
        else fn_8009BD6C(o, o->info->emitter);
    }
    float jitter = o->info->radius * 0.1f;
    float r = fn_801CDFCC(&lbl_80405F88, -jitter, jitter);
    fn_802066D8(o, o->info->radius + r);
    fn_80207D58(o, lbl_80405060[o->info->modelSet], 0);
    fn_8009A874(o, (o->info->flags & 0x4000040) != 0x40 || stationary);
    o->f590 = o->info->f30;
    o->f610 = 0.0f;
    o->f5fc = 0;
    o->f630 = 0.5f;
    o->f634 = 0.0f;
    if (o->type == 10) {
        if (Level() == 0x10 || Level() == 0x12 || Level() == 0x13) {
            fn_80205190(o, o->SizeX() * 4.0f);
            fn_802052A4(o, o->info->scale.y * o->SizeY());
            fn_802053BC(o, o->SizeZ() * 4.0f);
        } else {
            fn_80205190(o, o->info->scale.x * o->SizeX());
            fn_802052A4(o, o->info->scale.y * o->SizeY());
            fn_802053BC(o, o->info->scale.z * o->SizeZ());
        }
    } else {
        fn_80205190(o, o->info->scale.x * o->SizeX());
        fn_802052A4(o, o->info->scale.y * o->SizeY());
        fn_802053BC(o, o->info->scale.z * o->SizeZ());
    }
    if (o->type == 10) fn_801E4CF0(o, 0.1f);
    if (o->info->flags & 0x1000) {
        ModelInfo* m = fn_80276090(o->inst, 0);
        PORT_TEMP(Vec3f, d)(0.0f, -m->lift, 0.0f);
        fn_802082D8(o, &d, 0);
        o->Shift(d);
    }
    if (o->info->flags & 0x4000) {
        fn_8020B538(o, o->info->f34, o->info->f38);
        fn_8020B614(o, o->info->f3c);
    }
    if (o->info->flags & 0x10000000) o->inst->flags |= 0x10;
    if (o->info->flags & 0x20000000) fn_8027734C(o->inst, 1);
    o->f614 = 0.0f;
    if (lbl_803A0A94[0] == -1.0f) {
        float lo = -lbl_80406F68;
        float step = lbl_80406F6C * 0.005f;
        float top = 0.0f;
        int i;
        for (i = 0; i < 200; i++) {
            float x = (float)i * step + lo;
            float v = fn_8018D424(x);
            v += fn_8018D424(x * 2.0f);
            lbl_803A0A94[i] = v;
            float a = __builtin_fabsf(v);
            if (!(a <= top)) top = a;
        }
        for (i = 0; i < 200; i++) lbl_803A0A94[i] /= top;
    }
    if (o->info->flags & 0x48) fn_8029B57C(o->inst, 0);
    o->f604 = (o->info->flags >> 16) & 1;
    if (o->f604) fn_801CA53C(lbl_803D5340, o->handle, 0x20000);
    if (o->info && o->info->sound && *o->info->sound) o->voice->Play(o->info->sound);
    o->respawn = RespawnTime(o->type);
    return 1;
}
