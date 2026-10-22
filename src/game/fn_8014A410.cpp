// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x2c=0x92100000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80363588[], lbl_80363598[], lbl_803635A8[], lbl_803635B8[], lbl_803635CC[], lbl_803635E4[], lbl_803635F0[], lbl_80363608[], lbl_8036361C[], lbl_80363634[], lbl_80363644[];   // line formats
int fn_8018E650(char*, const char*, ...);       // out a1=4   (sprintf)
int fn_80190E70(const char*);            // in a1=4   (strlen)
void fn_801CEB50(U32 file, char* s, int n);     // in a2=4   (write to a text file)
}
static inline void Emit(char* s, char* buf)
{
    U32 file = F(U32, s, 0);
    fn_801CEB50(file, buf, fn_80190E70(buf));
}
// Writes record `idx` of a tuning table (s+0x2c, 0x2c-byte records: nine floats and two ints) to the open text file
// (s+0) as eleven formatted lines.
extern "C" void fn_8014A410(char* s, int idx)
{
    PORT_TEMP0(char, buf[0x50]);
    fn_8018E650(buf, lbl_80363588, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x0));
    Emit(s, buf);
    fn_8018E650(buf, lbl_80363598, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x4));
    Emit(s, buf);
    fn_8018E650(buf, lbl_803635A8, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x8));
    Emit(s, buf);
    fn_8018E650(buf, lbl_803635B8, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0xc));
    Emit(s, buf);
    fn_8018E650(buf, lbl_803635CC, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x10));
    Emit(s, buf);
    fn_8018E650(buf, lbl_803635E4, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x14));
    Emit(s, buf);
    fn_8018E650(buf, lbl_803635F0, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x18));
    Emit(s, buf);
    fn_8018E650(buf, lbl_80363608, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x1c));
    Emit(s, buf);
    fn_8018E650(buf, lbl_8036361C, (double)F(F32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x20));
    Emit(s, buf);
    fn_8018E650(buf, lbl_80363634, (int)F(S32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x24));
    Emit(s, buf);
    fn_8018E650(buf, lbl_80363644, (int)F(S32, F(GP(char), s, 0x2c) + idx * 0x2c, 0x28));
    Emit(s, buf);
}
