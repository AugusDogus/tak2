// ppcdiff-run: --sane PPC_VRET=4 PPC_RET=fn_80214620=1 PPC_POKE=0x80404EDC=0x92000000,0x920054a0=0x92100000,0x9210004c=0
// ppcdiff-run: --sane PPC_VRET=4 PPC_RET=fn_80214620=0 PPC_POKE=0x80404EDC=0x92000000,0x920054a0=0x92100000,0x9210004c=0
// ppcdiff-run: --sane PPC_VRET=4 PPC_RET=fn_80214620=1 PPC_POKE=0x80404EDC=0x92000000,0x920054a0=0x92100000,0x9210004c=0x800
// ppcdiff-run: --sane PPC_VRET=3 PPC_POKE=a1+0x154=0,a1+0x190=0,a1+0x1a0=0
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_VRET=4 PPC_RET=fn_80214620=1 PPC_POKE=0x80404EDC=0x92000000,0x920054a0=0x92100000,0x9210004c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92400000 PPC_POKE=0x92400000=0x92500000,0x92505bc4=0x92600000,0x92600080=0
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Cam;
struct Player { char pad[0x5bc4]; GP(Cam) cam; };
extern "C" {
extern GP(char) lbl_80404EDC;            // HUD / game state
extern char lbl_803D5340[];              // message hub
extern char lbl_803E0370[];
void fn_8003C2D8(char* p);
void fn_8005559C(char*, int, int, float);
void fn_801CA6EC(void*, int, void*, void*, void*);   // post a message
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object by id
void fn_80217568(void*, void*);
void fn_80294BF0(void*);
void fn_802F3C6C(char*);
}
struct CamMode { char pad[0xc]; VS4(a) virtual S32 Id(); };
struct Pose {
    Vec3f pos;
    Mtx33 rot;
};
static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
struct Cam {
    char pad[0x40];
    Pose cur;
    char modes[0x10];
    GP(CamMode) mode;
    S32 blending;
    F32 blend, t;
    char pad90[4];
    Pose from;
    int ModeId() { int id; if (!mode) id = 0; else id = mode->Id(); return id; }
    // switch the camera mode; on success the blend restarts, or from the current pose
    void Switch(int id) {
        if (fn_80214620(modes, id)) {
            t = 0.0f;
            if (blending) { t = blend; from.pos = cur.pos; CopyMtx(from.rot, cur.rot); }
        }
    }
};
// End of a scripted-view state (s; owner at +0): restores camera mode 4's saved settings from +0x1e8 and, when
// mode 4 is active and the HUD (+0x54a0) is not locked (bit 0x800 of +0x4c), switches the camera back to mode
// 0xa, restarting its blend. Then marks the HUD, posts message 0x2000d with the owner and the target's brain
// (+0x154), ends the letterbox fade and frees the two effect handles (+0x190, +0x1a0).
extern "C" void fn_80162618(char* s)
{
    fn_80217568(fn_8021467C(F(GP(Player), s, 0)->cam->modes, 4), s + 0x1e8);
    if (F(GP(Player), s, 0)->cam->ModeId() == 4 && !(F(U32, F(GP(char), lbl_80404EDC, 0x54a0), 0x4c) & 0x800))
        F(GP(Player), s, 0)->cam->Switch(0xa);
    fn_8003C2D8(F(GP(char), lbl_80404EDC, 0x54a0));
    char* tgt = F(GP(char), s, 0x154);
    fn_801CA6EC(lbl_803D5340, 0x2000d, 0, F(GP(char), s, 0), tgt != 0 ? tgt + 0x194 : (char*)0);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    fn_802F3C6C(lbl_803E0370);
    if (F(GP(void), s, 0x190) != 0) {
        fn_80294BF0(F(GP(void), s, 0x190));
        F(GP(void), s, 0x190) = 0;
    }
    if (F(GP(void), s, 0x1a0) != 0) {
        fn_80294BF0(F(GP(void), s, 0x1a0));
        F(GP(void), s, 0x1a0) = 0;
    }
}
