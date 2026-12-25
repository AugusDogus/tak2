#include "port/types.h"
extern "C" {
extern char lbl_8037FDE8[], lbl_80344EA0[];
extern S32 lbl_80406FD8;
}
struct Ray {
    char pad[0x1c];
    U32 flags;
    F32 f20, f24, f28;
    S32 owner;
    // Set the end distance that belongs to the query type.
    void SetRange(float t) {
        switch (flags & lbl_80406FD8) {
        case 0x10: f24 = t; break;
        case 0x20: f20 = t; break;
        case 0x30: f28 = t; break;
        }
    }
};
// Destructor: restores the table; when it owns the pending value (+0x68) publishes it to the owner's slot selected by the mode mask; frees the object when bit 0 of the flags is set.
extern "C" void fn_80237CBC(char* o, int flags)
{
    PORT_F(char*, o, 0x10) = lbl_8037FDE8;
    if (PORT_F(S32, o, 0x68)) {
        char* q = PORT_F(char*, o, 0x18);
        int v = PORT_F(S32, o, 0x6c);
        float f = PORT_F(F32, o, 0x70);
        if (PORT_F(S32, q, 0x30)) {
            if ((int)o == PORT_F(S32, q, 0x2c)) {
                ((Ray*)q)->owner = v;
                ((Ray*)q)->SetRange(f);
            }
        }
    }
    PORT_F(char*, o, 0x10) = lbl_80344EA0;
    if (flags & 1) delete o;
}
