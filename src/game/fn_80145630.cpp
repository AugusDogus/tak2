// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x78=0,a1+0x7c=0,a1+0x80=0,a1+0xac=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a2+0x44=0,a2+0x48=0,a2+0x4c=0,a2+0x50=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80143D50(char* self, char* veh);
void fn_80145610(char*);
U32 fn_802A5D44(int);                    // object by save id
}
struct Comp { char pad[4]; VS7(a) virtual void Restored(); };
// Saves (save != 0) or restores the vehicle-driving component (s) to/from a 0x6c-byte record: two vectors, eleven
// floats, four words, three shorts, the bit s+0xa8 (bit 0x8000 of the record's +0x68 word) and its four object links
// (s+0x78, +0x7c, +0x80, +0xac) as save ids (object+0x108). A restore re-attaches the vehicle (fn_80143D50) and calls
// the component's virtual slot 7; both directions end with fn_80145610.
extern "C" void fn_80145630(char* s, char* rec, int save)
{
    if (save != 0) {
        F(U32, rec, 0x0) = F(U32, s, 0xcc);
        F(U32, rec, 0x4) = F(U32, s, 0xd0);
        F(U32, rec, 0x8) = F(U32, s, 0xd4);
        F(U32, rec, 0xc) = F(U32, s, 0xd8);
        F(U32, rec, 0x10) = F(U32, s, 0xdc);
        F(U32, rec, 0x14) = F(U32, s, 0xe0);
        F(F32, rec, 0x18) = F(F32, s, 0x70);
        F(F32, rec, 0x1c) = F(F32, s, 0x74);
        F(F32, rec, 0x20) = F(F32, s, 0x84);
        F(F32, rec, 0x24) = F(F32, s, 0x88);
        F(F32, rec, 0x28) = F(F32, s, 0x8c);
        F(F32, rec, 0x2c) = F(F32, s, 0x98);
        F(F32, rec, 0x30) = F(F32, s, 0x9c);
        F(F32, rec, 0x34) = F(F32, s, 0xa4);
        F(F32, rec, 0x38) = F(F32, s, 0xb4);
        F(F32, rec, 0x3c) = F(F32, s, 0xb8);
        F(F32, rec, 0x40) = F(F32, s, 0xbc);
        F(S32, rec, 0x50) = 0;
        F(S32, rec, 0x44) = 0;
        F(S32, rec, 0x48) = 0;
        F(S32, rec, 0x4c) = 0;
        F(U32, rec, 0x54) = F(U32, s, 0x68);
        F(U32, rec, 0x58) = F(U32, s, 0xb0);
        F(U32, rec, 0x5c) = F(U32, s, 0xc0);
        F(U32, rec, 0x60) = F(U32, s, 0xc4);
        F(U16, rec, 0x64) = F(U16, s, 0x64);
        F(U16, rec, 0x66) = F(U16, s, 0x6c);
        F(U16, rec, 0x68) = F(U16, s, 0xa0);
        F(U32, rec, 0x68) = (F(U32, rec, 0x68) & ~0x8000u) | ((F(U32, s, 0xa8) << 15) & 0x8000u);
        if (F(GP(char), s, 0x78) != 0)
            F(U32, rec, 0x44) = F(U32, F(GP(char), s, 0x78), 0x108);
        if (F(GP(char), s, 0x7c) != 0)
            F(U32, rec, 0x48) = F(U32, F(GP(char), s, 0x7c), 0x108);
        if (F(GP(char), s, 0x80) != 0)
            F(U32, rec, 0x4c) = F(U32, F(GP(char), s, 0x80), 0x108);
        if (F(GP(char), s, 0xac) != 0)
            F(U32, rec, 0x50) = F(U32, F(GP(char), s, 0xac), 0x108);
    } else {
        F(U32, s, 0xcc) = F(U32, rec, 0x0);
        F(U32, s, 0xd0) = F(U32, rec, 0x4);
        F(U32, s, 0xd4) = F(U32, rec, 0x8);
        F(U32, s, 0xd8) = F(U32, rec, 0xc);
        F(U32, s, 0xdc) = F(U32, rec, 0x10);
        F(U32, s, 0xe0) = F(U32, rec, 0x14);
        F(F32, s, 0x70) = F(F32, rec, 0x18);
        F(F32, s, 0x74) = F(F32, rec, 0x1c);
        F(F32, s, 0x84) = F(F32, rec, 0x20);
        F(F32, s, 0x88) = F(F32, rec, 0x24);
        F(F32, s, 0x8c) = F(F32, rec, 0x28);
        F(F32, s, 0x98) = F(F32, rec, 0x2c);
        F(F32, s, 0x9c) = F(F32, rec, 0x30);
        F(F32, s, 0xa4) = F(F32, rec, 0x34);
        F(F32, s, 0xb4) = F(F32, rec, 0x38);
        F(F32, s, 0xb8) = F(F32, rec, 0x3c);
        F(F32, s, 0xbc) = F(F32, rec, 0x40);
        F(U32, s, 0x68) = F(U32, rec, 0x54);
        F(U32, s, 0xb0) = F(U32, rec, 0x58);
        F(U32, s, 0xc0) = F(U32, rec, 0x5c);
        F(U32, s, 0xc4) = F(U32, rec, 0x60);
        F(U16, s, 0x64) = F(U16, rec, 0x64);
        F(U16, s, 0x6c) = F(U16, rec, 0x66);
        F(U16, s, 0xa0) = F(U16, rec, 0x68);
        F(U32, s, 0xa8) = (F(U32, rec, 0x68) >> 15) & 1;
        if (F(S32, rec, 0x44) != 0)
            F(U32, s, 0x78) = fn_802A5D44(F(S32, rec, 0x44));
        if (F(S32, rec, 0x48) != 0)
            F(U32, s, 0x7c) = fn_802A5D44(F(S32, rec, 0x48));
        if (F(S32, rec, 0x4c) != 0)
            F(U32, s, 0x80) = fn_802A5D44(F(S32, rec, 0x4c));
        if (F(S32, rec, 0x50) != 0)
            F(U32, s, 0xac) = fn_802A5D44(F(S32, rec, 0x50));
        fn_80143D50(s, F(GP(char), s, 0x78));
        ((Comp*)s)->Restored();
    }
    fn_80145610(s);
}
