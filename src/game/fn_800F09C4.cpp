// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x24,0x80399bb0=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x18,0x80399940=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x18,0x80399940=0,0x80404EDC=0x92300000,0x923000f0=0,a1+0x658=0,a1+0x664=0,a1+0x66c=0
#include "port/types.h"
struct LevelRow { S32 id; GP(char) dir; char pad8[0x20 - 8]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Options { char pad[0xf0]; S32 split; };
extern "C" LevelRow lbl_80399440[];
extern "C" GP(World) lbl_80404F64;
extern "C" GP(Options) lbl_80404EDC;
extern "C" void fn_8029F9D8(void*);                 // free a screen quad
struct Text {
    char pad[0x1ec];
    Text() asm("fn_802D6D08");
    void Destroy(int) asm("fn_802D6D6C");
    ~Text() { Destroy(2); }
    int Init() asm("fn_802D6DF4");
    int Clear() asm("fn_802D7078");
    int Copy(const Text& o) asm("fn_80181284");
    Text& operator=(const Text& o) { Copy(o); return *this; }
};
struct Marker {
    F32 x, y, w, h, u, v;
    S32 flip;
    F32 f1c, f20;
    GP(void) q0;
    GP(void) q1;
    GP(void) q2;
    Text label;
};
static inline bool TwoMarkers(Options* o) {
    U32 f = lbl_80399440[lbl_80404F64->level->cur].flags;
    bool r = false;
    if ((f & 0x10) || (o->split && (f & 0x40))) r = true;
    return r;
}
struct Hud {
    S32 count;
    Marker m[3];
    GP(void) quads[2][4];
    Text a, b;
    S32 fA50[2];
    S32 fA58[2];
    Hud();
    ~Hud();
};
inline Hud::~Hud() {
    int n = 3;
    if (TwoMarkers(lbl_80404EDC)) n = 2;
    if (lbl_80404F64->level->cur == 0x24) n = 1;
    for (int i = 0; i < n; i++) {
        fn_8029F9D8(m[i].q0);
        fn_8029F9D8(m[i].q1);
        fn_8029F9D8(m[i].q2);
        m[i].q0 = 0;
        m[i].q1 = 0;
        m[i].q2 = 0;
        m[i].label.Clear();
    }
    if (lbl_80404F64->level->cur == 0x18) {
        for (int i = 0; i < 2; i++) {
            for (int k = 0; k < 4; k++) {
                if (quads[i][k]) {
                    fn_8029F9D8(quads[i][k]);
                    quads[i][k] = 0;
                }
            }
        }
    }
    a.Clear();
    b.Clear();
}
extern "C" void fn_800F09C4(Hud* h, int flags) {
    h->~Hud();
    if (flags & 1) delete (char*)h;
}
