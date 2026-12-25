#include "port/types.h"
extern "C" {
extern const char lbl_8037B2C4[], lbl_8037B2B8[];
int File_Write(int f, const char* s, int n);
}
// Write "<prefix>s<newline>" (s of n bytes) to the file at +0xc.
extern "C" void TableFile__WriteToken(char* o, const char* s, int n)
{
    File_Write(PORT_F(S32, o, 0xc), lbl_8037B2C4, 1);
    File_Write(PORT_F(S32, o, 0xc), s, n);
    File_Write(PORT_F(S32, o, 0xc), lbl_8037B2B8, 1);
}
