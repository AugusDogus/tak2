// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x92002824=0,a1+0=0x92100000,0x921003e0=0x92200000
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x92002824=1,a1+0=0x92100000,0x921003e0=0x92200000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xf0=0x92000000,0x92002824=1,a1+0=0x92100000,0x921003e0=0x92200000
#include "port/types.h"
extern "C" {
void fn_80140BC0(char* t, char* p);                 // copy a transform
void fn_8012BF00(void* a);                          // reset the steering
void fn_8012AA6C(void* p);                          // reset the drive
void fn_801150F4(void*, const char*, int, int);     // show / hide a prompt
void fn_8010F194(void*, void*);                     // bind the path to the player
void fn_801187FC(void*, int, int, int, int, int);   // set the move mode
extern F32 lbl_803D527C[];                          // frame time
}
struct Aim { char pad[4]; virtual void Set(S32* on); };
struct Player {
    char pad[0x36c]; F32 yaw; char p370[0x70]; GP(Aim) aim;
    void SetAim(int v) { S32 x = v; aim->Set(&x); }
};
struct Vehicle { char pad[0x128]; char a[0x440]; char b[0x22a4]; S32 x280c; char p2810[0x14]; S32 moving; };
struct Ride {
    GP(Player) pl; S32 x4; char path[0xe8]; GP(Vehicle) veh; char pf4[0x1f4];
    F32 x2e8, x2ec; S32 x2f0; char p2f4[0xc]; F32 hist[3];
    S32 x30c, x310, x314, x318, x31c, x320, x324;
};
// Start of the vehicle ride: the vehicle's (+0xf0) seat transform is copied, the ride state cleared, both movement
// prompts shown, the path bound and move mode 0x100 set; the ride timer starts at one frame when the vehicle is
// already moving (+0x2824), the slot (+0x2f0) is -1, the aim is set on and the yaw history (+0x300, 3 entries)
// filled with the player's yaw.
extern "C" void fn_8012E870(Ride* p)
{
    fn_80140BC0(p->veh->a, p->veh->b);
    p->x30c = 0;
    p->x310 = 0;
    p->x314 = 0;
    fn_8012BF00(p);
    fn_8012AA6C(p);
    fn_801150F4(p->pl, "translationAllowed", 1, 0);
    fn_801150F4(p->pl, "rotationAllowed", 1, 0);
    fn_8010F194(p->pl, p->path);
    fn_801187FC(p->pl, 0x100, 0, 1, 0, 1);
    p->x2ec = 0.0f;
    p->x2e8 = p->veh->moving ? (float)lbl_803D527C[0] : 0.0f;
    p->x2f0 = -1;
    p->x318 = 0;
    p->x31c = 0;
    p->x320 = 0;
    p->veh->x280c = 0;
    p->x324 = 0;
    p->pl->SetAim(1);
    for (int i = 0; i < 3; i++) p->hist[i] = p->pl->yaw;
}
