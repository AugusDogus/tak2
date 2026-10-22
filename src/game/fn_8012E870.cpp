// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x92002824=0,a1+0=0x92100000,0x921003e0=0x92200000
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x92002824=1,a1+0=0x92100000,0x921003e0=0x92200000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xf0=0x92000000,0x92002824=1,a1+0=0x92100000,0x921003e0=0x92200000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_80140BC0(char* t, char* p);                 // copy a transform
void fn_8012BF00(void* a);                          // reset the steering
void fn_8012AA6C(char* p);                          // reset the drive
void fn_801150F4(char*, const char*, int, int);     // show / hide a prompt
void fn_8010F194(void*, void*);                     // bind the path to the player
void fn_801187FC(char*, int, int, int, int, int);   // set the move mode
extern float lbl_803D527C[];                        // frame time
extern const float lbl_80360EFC[];                  // 0
extern const char lbl_8035F4A0[];                   // "translationAllowed"
extern const char lbl_8035F4B4[];                   // "rotationAllowed"
}
struct Aim { char pad[4]; virtual void Set(int* on); };   // +0x3e0 of the player
// Equivalent (74%): our compile keeps the zero constant in a saved register across the calls; the original reloads it.
// Start of the vehicle ride: the vehicle's (+0xf0) seat transform is copied, the ride state cleared, both movement
// prompts shown, the path bound and move mode 0x100 set; the ride timer starts at one frame when the vehicle is
// already moving (+0x2824), the slot (+0x2f0) is -1, the aim is set on and the yaw history (+0x300, 3 entries)
// filled with the player's yaw.
extern "C" void fn_8012E870(char* c)
{
    fn_80140BC0(F(GP(char), c, 0xf0) + 0x128, F(GP(char), c, 0xf0) + 0x568);
    F(S32, c, 0x314) = 0;
    F(S32, c, 0x30c) = 0;
    F(S32, c, 0x310) = 0;
    fn_8012BF00(c);
    fn_8012AA6C(c);
    fn_801150F4(F(GP(char), c, 0), lbl_8035F4A0, 1, 0);
    fn_801150F4(F(GP(char), c, 0), lbl_8035F4B4, 1, 0);
    fn_8010F194(F(GP(char), c, 0), c + 8);
    fn_801187FC(F(GP(char), c, 0), 0x100, 0, 1, 0, 1);
    float t = lbl_80360EFC[0];
    F(F32, c, 0x2ec) = t;
    if (F(S32, F(GP(char), c, 0xf0), 0x2824) != 0) t = lbl_803D527C[0];
    F(F32, c, 0x2e8) = t;
    F(S32, c, 0x2f0) = -1;
    F(S32, c, 0x318) = 0;
    F(S32, c, 0x31c) = 0;
    F(S32, c, 0x320) = 0;
    F(S32, F(GP(char), c, 0xf0), 0x280c) = 0;
    F(S32, c, 0x324) = 0;
    Aim* aim = F(GP(Aim), F(GP(char), c, 0), 0x3e0);
    int on = 1;
    aim->Set(&on);
    for (int i = 0; i < 3; i++) F(F32, c, 0x300 + i * 4) = F(F32, F(GP(char), c, 0), 0x36c);
}
