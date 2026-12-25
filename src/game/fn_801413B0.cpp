#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int Skeleton__FindBoneByName(int tbl, int* out, const char* name);       // out a2=1   (bone lookup)
void fn_802AD470(void*, float);                              // bone weight
void SfxLoop_Stop(char*);                                     // release a held reference
void CEventDispatcher_Send(void*, int, void*, void*, void*);           // send a message
void fn_8020B4F8(void*);                                     // stop the animation blend
void fn_802066D8(void* o, float f);                          // set the animation speed
extern char gEvents[];                                  // message dispatcher
extern const char lbl_8035C058[];                            // "spine1"
extern const float lbl_80362F24[];                           // 1
extern const float lbl_80362F28[];                           // 0
extern const float lbl_80362F2C[];                           // 0.02
}
// End of a grab (sends 0x20026 with the owner and the rider's +0x194 block): restores the spine1 bone weight, drops the held reference (+0x13c) and, if a rider (+0x6364 of the
// owner) is still attached, restores its +0x128, sends message 0x20026 (unless the flags +0x134 read 0x200 of 0x204),
// stops its animation (unless in state +0x538), and either flags it falling (+0x4fc/+0x4f4, model bit 0x20 clear) or
// zeroes its gravity and lifts it by 0.02. Flags and rider are then cleared.
extern "C" void fn_801413B0(char* c)
{
    int bone;
    Skeleton__FindBoneByName(F(S32, F(GP(char), F(GP(char), c, 0), 0x80), 0xc), &bone, lbl_8035C058);
    fn_802AD470((void*)bone, lbl_80362F24[0]);
    if (F(S32, c, 0x13c) != 0) SfxLoop_Stop(c + 0x13c);
    char* rider = F(GP(char), F(GP(char), c, 0), 0x6364);
    if (rider != 0) {
        F(S32, rider, 0x128) = F(S32, c, 0x130);
        if ((F(U32, c, 0x134) & 0x204) != 0x200) {
            char* r2 = F(GP(char), F(GP(char), c, 0), 0x6364);
            CEventDispatcher_Send(gEvents, 0x20026, 0, F(GP(char), c, 0), r2 != 0 ? r2 + 0x194 : 0);
        }
        if (F(S32, F(GP(char), F(GP(char), c, 0), 0x6364), 0x538) == 0) {
            fn_8020B4F8(F(GP(char), F(GP(char), c, 0), 0x6364));
            fn_802066D8(F(GP(char), F(GP(char), c, 0), 0x6364), lbl_80362F28[0]);
        }
        char* r3 = F(GP(char), F(GP(char), c, 0), 0x6364);
        U32 bit = F(U32, F(GP(char), r3, 0x80), 0x104) & 0x20;
        if (bit == 0) {
            F(S32, r3, 0x4fc) = 1;
            F(U32, F(GP(char), F(GP(char), c, 0), 0x6364), 0x4f4) = bit;
        } else {
            F(F32, r3, 0x534) = lbl_80362F28[0];
            Vec3f* pos = &F(Vec3f, F(GP(char), F(GP(char), c, 0), 0x6364), 0x34);
            pos->y += lbl_80362F2C[0];
        }
    }
    F(S32, c, 0x134) = 0;
    F(GP(char), F(GP(char), c, 0), 0x6364) = 0;
}
