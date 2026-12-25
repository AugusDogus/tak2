// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* fn_801BB95C(unsigned int);
char* fn_80190CB4(char*, const char*);
int fn_801C1D78(void*, const char*);
int fn_801C211C(void*, const char*, const char*);
void fn_801C239C(void*, const char*);
char* fn_80190DEC(char*, const char*);
int fn_80190E70(const char*);
extern GP(void) lbl_804056A0;
}
// Set the sound's name (copied to a new buffer at +0x1c) and register it under "sub/name"; clears it when name is empty.
extern "C" void fn_801CDB30(char* self, char* name, char* sub)
{
    char path[128];
    if (name != 0 && *name != 0) {
        char* copy = fn_801BB95C(fn_80190E70(name) + 1);
        PORT_F(GP(char), self, 0x1c) = copy;
        fn_80190DEC(copy, name);
        if (sub != 0 && *sub != 0) {
            fn_80190DEC(path, sub);
            fn_80190CB4(path, "\\");
            fn_80190CB4(path, PORT_F(GP(char), self, 0x1c));
        } else {
            fn_80190DEC(path, PORT_F(GP(char), self, 0x1c));
        }
        fn_801C1D78(lbl_804056A0, PORT_F(GP(char), self, 0x1c));
        fn_801C211C(lbl_804056A0, PORT_F(GP(char), self, 0x1c), path);
    } else {
        PORT_F(GP(char), self, 0x1c) = 0;
    }
    char* vt = PORT_F(GP(char), self, 0x18);
    PORT_FNAT(void, (void*), vt, 0x1c)(self + PORT_F(S16, vt, 0x18));
    if (PORT_F(GP(char), self, 0x1c) != 0) {
        fn_801C239C(lbl_804056A0, PORT_F(GP(char), self, 0x1c));
        fn_801C1D78(lbl_804056A0, PORT_F(GP(char), self, 0x1c));
    }
}
