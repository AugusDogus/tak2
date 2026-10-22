// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,a1+0xf0=0x92100000,0x920003e0=0x92200000,0x80404EDC=0x92300000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,a1+0xf0=0x92100000,0x920003e0=0x92200000,0x80404EDC=0x92300000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_80155080(char*, const char*);                 // name a bound box
int fn_8023B958(void*, const char*, unsigned char*);  // out a3=1   bone index by name
void fn_80140B64(char* t, char* p);                   // copy a transform (rotation)
void fn_80140BC0(char* t, char* p);                   // copy a transform
void fn_8010F194(void*, void*);                       // bind the path to the player
void fn_801150F4(char*, const char*, int, int);       // show / hide a prompt
void fn_801187FC(char*, int, int, int, int, int);     // set the move mode
void fn_8005559C(char*, int, int, float);             // HUD meter show
extern GP(char) lbl_80404EDC;                         // HUD
extern const char lbl_8035F6F4[];                     // lbl_8035F6F4
extern const char lbl_8035F700[];                     // lbl_8035F700
extern const char lbl_8036077C[];                     // lbl_8036077C
}
struct Aim { char pad[4]; virtual void Set(int* on); };   // +0x3e0 of the player
// Owns .rodata 0x803649FC-0x80364A0C ("AnmlBoundBo", 0): both literals are used only here.
// Start of the animal ride: names the bound box, saves the player's foot bones (+0x188/+0x189) and looks them up
// again, swaps them with the animal's (+0x28e0/+0x28e1, saved at +0x18a/+0x18b), copies the animal's seat
// transforms, binds the path, shows the underControl prompt, sets move mode 0x100, aims on and shows the HUD meter.
extern "C" void fn_8015ABA4(char* c)
{
    fn_80155080(c + 0x110, "AnmlBoundBo");
    char* pl = F(GP(char), c, 0);
    F(U8, c, 0x189) = F(U8, pl, 0x6330);
    F(U8, c, 0x188) = F(U8, pl, 0x632f);
    fn_8023B958(pl, lbl_8035F6F4, (unsigned char*)(pl + 0x632f));
    fn_8023B958(F(GP(char), c, 0), lbl_8035F700, (unsigned char*)(F(GP(char), c, 0) + 0x6330));
    char* an = F(GP(char), c, 0xf0);
    char* pl2 = F(GP(char), c, 0);
    F(U8, c, 0x18a) = F(U8, an, 0x28e0);
    F(U8, c, 0x18b) = F(U8, an, 0x28e1);
    U8 fr = F(U8, pl2, 0x632f);
    U8 fl = F(U8, pl2, 0x6330);
    F(U8, an, 0x28e0) = fr;
    F(U8, an, 0x28e1) = fl;
    fn_80140B64(F(GP(char), c, 0xf0) + 0x128, F(GP(char), c, 0xf0) + 0x3b8);
    fn_80140BC0(F(GP(char), c, 0xf0) + 0x128, F(GP(char), c, 0xf0) + 0x568);
    fn_8010F194(F(GP(char), c, 0), c + 8);
    fn_801150F4(F(GP(char), c, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), c, 0), 0x100, 1, 1, 0, 1);
    Aim* aim = F(GP(Aim), F(GP(char), c, 0), 0x3e0);
    int on = 1;
    aim->Set(&on);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
}
