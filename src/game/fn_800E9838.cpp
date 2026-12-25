#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int sprintf(char*, const char*, ...);   // sprintf
int strlen(const char*);               // strlen
void TableFile__WriteToken(char*, char*, int);        // write bytes to the text file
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
    sprintf(buf, lbl_8035DFDC, F(GP(Surface), p, 0x2c)[i].latStatic);
    TableFile__WriteToken(F(GP(char), p, 0), buf, strlen(buf));
    sprintf(buf, lbl_8035DFEC, F(GP(Surface), p, 0x2c)[i].latDynamic);
    TableFile__WriteToken(F(GP(char), p, 0), buf, strlen(buf));
    sprintf(buf, lbl_8035E000, F(GP(Surface), p, 0x2c)[i].longStatic);
    TableFile__WriteToken(F(GP(char), p, 0), buf, strlen(buf));
    sprintf(buf, lbl_8035E014, F(GP(Surface), p, 0x2c)[i].longDynamic);
    TableFile__WriteToken(F(GP(char), p, 0), buf, strlen(buf));
    sprintf(buf, lbl_8035E028, F(GP(Surface), p, 0x2c)[i].rollDamping);
    TableFile__WriteToken(F(GP(char), p, 0), buf, strlen(buf));
}
