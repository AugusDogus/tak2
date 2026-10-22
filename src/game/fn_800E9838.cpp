// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x2c=0x92000000 PPC_RET=fn_80190E70=12
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x2c=0x92000000 PPC_RET=fn_80190E70=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=2 PPC_POKE=a1+0x2c=0x92000000 PPC_RET=fn_80190E70=5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int fn_8018E650(char*, const char*, ...);   // sprintf
int fn_80190E70(const char*);               // strlen
void fn_801CEB50(char*, char*, int);        // write bytes to the text file
extern const char lbl_8035DFDC[];           // "latStaticCOF %f"
extern const char lbl_8035DFEC[];           // "latDynamicCOF %f"
extern const char lbl_8035E000[];           // "longStaticCOF %f"
extern const char lbl_8035E014[];           // "longDynamicCOF %f"
extern const char lbl_8035E028[];           // "rollDamping %f"
}
struct Surface { F32 latStatic, latDynamic, longStatic, longDynamic, rollDamping; };   // 0x14 bytes
// Writes the five friction values of surface i (table at +0x2c) as text lines to the file at +0.
extern "C" void fn_800E9838(char* p, int i)
{
    char buf[80];
    fn_8018E650(buf, lbl_8035DFDC, F(GP(Surface), p, 0x2c)[i].latStatic);
    fn_801CEB50(F(GP(char), p, 0), buf, fn_80190E70(buf));
    fn_8018E650(buf, lbl_8035DFEC, F(GP(Surface), p, 0x2c)[i].latDynamic);
    fn_801CEB50(F(GP(char), p, 0), buf, fn_80190E70(buf));
    fn_8018E650(buf, lbl_8035E000, F(GP(Surface), p, 0x2c)[i].longStatic);
    fn_801CEB50(F(GP(char), p, 0), buf, fn_80190E70(buf));
    fn_8018E650(buf, lbl_8035E014, F(GP(Surface), p, 0x2c)[i].longDynamic);
    fn_801CEB50(F(GP(char), p, 0), buf, fn_80190E70(buf));
    fn_8018E650(buf, lbl_8035E028, F(GP(Surface), p, 0x2c)[i].rollDamping);
    fn_801CEB50(F(GP(char), p, 0), buf, fn_80190E70(buf));
}
