#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8036DB90[];              // vtable of this class
extern char lbl_8036DC88[];              // vtable of the message handler entries
extern const U32 lbl_80360C50[];         // 29 member-function pointers (8 bytes each)
void fn_8013DBD8(void*, int, int);                 // base constructor
}
// Constructor: base class, vtable, and 29 message handler entries at +0x110 (16 bytes each: vtable, owner, member
// function pointer), then two fields cleared.
extern "C" char* fn_8012A5B4(char* self, int pa4, int pa5)
{
    fn_8013DBD8(self, pa4, pa5);
    F(GP(char), self, 4) = lbl_8036DB90;
    for (int i = 0; i < 29; i++) {
        char* e = self + 0x110 + i * 0x10;
        F(GP(char), e, 0x0) = lbl_8036DC88;
        F(U32, e, 0x8) = lbl_80360C50[i * 2];
        F(U32, e, 0xc) = lbl_80360C50[i * 2 + 1];
        F(GP(char), e, 0x4) = self;
    }
    F(S32, self, 0x2e0) = 0;
    F(F32, self, 0x328) = 0.0f;
    return self;
}
