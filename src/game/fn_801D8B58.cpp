#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8029B57C(char* p, int z);
}
// Resets the entry's data block and every element (0xb0 bytes each) of its element list (+0xa4).
extern "C" void fn_801D8B58(void* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0);
    fn_8029B57C(PORT_F(char*, p, 0x80), 0);
    char* l = PORT_F(char*, p, 0xa4);
    if (l) {
        int i = 0;
        if (i < PORT_F(S32, l, 4)) {
        int off = 0;
        do {
            fn_8029B57C(PORT_F(char*, PORT_F(char*, p, 0xa4), 0xc) + off, 0);
            i++;
            off += 0xb0;
        } while (i < PORT_F(S32, PORT_F(char*, p, 0xa4), 4));
        }
    }
}
