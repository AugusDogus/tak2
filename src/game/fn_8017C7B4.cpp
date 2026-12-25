// ppcdiff-run: PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92100000,0x92105bc4=0x92200000,0x92200084=1
// ppcdiff-run: PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92100000,0x92105bc4=0x92200000,0x92200084=0
// ppcdiff-run: PPC_RET=fn_80214620=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff: vfill=1 vstk=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Mat3 {
    F32 m[9];
    Mat3& operator=(const Mat3& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct CamMode { char pad[0xc]; VS4(a) virtual int Id(); };
struct CamModes {
    char pad[0x10];
    GP(CamMode) cur;
};
extern "C" {
extern GP(char) lbl_80404EDC;            // HUD
int fn_80214620(CamModes*, int);         // camera mode switch
char* fn_8021467C(CamModes*, int);       // camera of a mode
}
struct Camera {
    char pad[0x40];
    Vec3f pos;                           // +0x40
    Mat3 rot;                            // +0x4c
    CamModes modes;                      // +0x70
    S32 blend;                           // +0x84
    F32 blendTime, time;                 // +0x88
    S32 x90;
    Vec3f fromPos;                       // +0x94
    Mat3 fromRot;                        // +0xa0
    void SetMode(int m) {
        if (fn_80214620(&modes, m)) {
            time = 0.0f;
            if (blend) {
                time = blendTime;
                fromPos = pos;
                fromRot = rot;
            }
        }
    }
};
struct Probe { char pad[4]; virtual void Set(S32* v); };
struct Player {
    char pad0[0x3e0];
    GP(Probe) probe;                     // +0x3e0
    char pad3e4[0x5bc4 - 0x3e4];
    GP(Camera) camera;                   // +0x5bc4
    char pad5bc8[0x632f - 0x5bc8];
    U8 footLeft, footRight;              // +0x632f
    char pad6331[0x6374 - 0x6331];
    S32 m6374;
};
struct Handle {
    char pad0[0x128];
    char feet[0x4fc - 0x128];            // +0x128
    char left[0x568 - 0x4fc], right[0x28e0 - 0x568];
    U8 footLeft, footRight;              // +0x28e0
    void SetFeet(int l, int r) { footLeft = l; footRight = r; }
};
struct State {
    GP(Player) player;
    char pad4[4];
    char slots[0xf0 - 8];                // +8
    GP(Handle) handle;                   // +0xf0
    char padf4[0x158 - 0xf4];
    U8 left, right, handleLeft, handleRight;   // +0x158
    S32 m15c, m160, m164, m168, m16c, m170, m174;
    char pad178[0x184 - 0x178];
    S32 cameraMode;                      // +0x184
    char pad188[8];
    S32 m190, m194, m198, m19c;
};
extern "C" {
void fn_8005559C(char*, int, int, float);       // HUD prompt
void fn_801001B0(char* p, const Vec3f& off);   // in a2=3
void fn_8010F194(Player*, char*);
void fn_801150F4(Player*, const char*, int, int);
int fn_801187FC(Player*, int, int, int, int, int);   // start a move
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
int fn_8023B958(Player*, const char*, U8*);      // bone index by name
}
// Entering a ride state of a player component (s; *s = player, ride handle s+0xf0): the player's two foot bone
// indices are saved and re-resolved, the handle's own pair saved and replaced by the player's, two tables of the
// handle rebuilt, the component hooked up (fn_8010F194), the input consumed and move 0x100 started; the player's
// +0x3e0 probe is switched on, the camera goes to mode 5 (old mode kept in s+0x184, view saved for blending) with the
// offset (0, 3.5, -4), the HUD prompt is cleared, the player's +0x6374 saved (s+0x170) and set to -1, and the
// state's counters zeroed.
extern "C" void fn_8017C7B4(State* s)
{
    s->right = s->player->footRight;
    s->left = s->player->footLeft;
    fn_8023B958(s->player, "footLeft", &s->player->footLeft);
    fn_8023B958(s->player, "footRight", &s->player->footRight);
    s->handleLeft = s->handle->footLeft;
    s->handleRight = s->handle->footRight;
    s->handle->SetFeet(s->player->footLeft, s->player->footRight);
    fn_80140B64(s->handle->feet, s->handle->left);
    fn_80140BC0(s->handle->feet, s->handle->right);
    fn_8010F194(s->player, s->slots);
    fn_801150F4(s->player, "underControl", 1, 0);
    fn_801187FC(s->player, 0x100, 1, 1, 0, 1);
    {
        Probe* pr = s->player->probe;
        PORT_TEMP0(S32, on);
        on = 1;
        pr->Set(&on);
    }
    Camera* cam = s->player->camera;
    CamModes* modes = &cam->modes;
    s->cameraMode = modes->cur->Id();
    cam->SetMode(5);
    char* c = fn_8021467C(&cam->modes, 5);
    fn_801001B0(c, Vec3f(0.0f, 3.5f, -4.0f));
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    s->m170 = s->player->m6374;
    s->player->m6374 = -1;
    s->m15c = 0;
    s->m160 = 0;
    s->m164 = 0;
    s->m16c = 0;
    s->m190 = 0;
    s->m174 = 0;
    s->m19c = 0;
    s->m198 = 0;
}
