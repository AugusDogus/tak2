#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0xa0]; VS2(a) virtual void Setup(const char*, float, float, float, float, float, int, int, int, int, int, int, int, int, int); };
extern "C" {
extern char gAttrReader[];
extern char lbl_8037CE90[];
extern char lbl_8037CE9C[];
extern char lbl_8037CEA8[];
extern char lbl_8037CEB8[];
extern char lbl_8037CEC8[];
extern char lbl_8037CEDC[];
extern char lbl_8037CEEC[];
extern char lbl_8037CEF8[];
extern char lbl_8037CF08[];
extern char lbl_8037CF14[];
extern char lbl_8037CF20[];
extern char lbl_8037CF34[];
extern char lbl_8037CF40[];
extern char lbl_8037CF54[];
extern char lbl_8037CF64[];
extern char lbl_8037CF7C[];
extern char lbl_8037CF90[];
extern char lbl_8037CFA4[];
extern char lbl_8037CFB0[];
extern char lbl_8037CFC4[];
extern char lbl_8037CFD4[];
extern char lbl_8037CFF4[];
extern char lbl_8037D00C[];
extern char lbl_8037D028[];
extern char lbl_8037D03C[];
extern char lbl_8037D054[];
extern char lbl_8037D068[];
extern char lbl_8037D078[];
void fn_801E1DFC(void*);
void AttribReader_BeginSection(void*, const char*);
const char* Attr_ReadString(void*, const char*, const char*);
float Attr_ReadFloat(void*, const char*, const char*);
int Attr_ReadInt(void*, const char*, const char*);
}
extern "C" void fn_801FCFD4(Obj* o, int arg)
{
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, lbl_8037CE90);
    F(int, o, 4) = 0;
    const char* p = Attr_ReadString(gAttrReader, lbl_8037CE9C, lbl_8037CE9C);
    if (p && *p) {
        float f0 = Attr_ReadFloat(gAttrReader, lbl_8037CEA8, lbl_8037CEB8);
        float f1 = Attr_ReadFloat(gAttrReader, lbl_8037CEC8, lbl_8037CEDC);
        float f2 = Attr_ReadFloat(gAttrReader, lbl_8037CEEC, lbl_8037CEF8);
        float f3 = Attr_ReadFloat(gAttrReader, lbl_8037CF08, lbl_8037CF14);
        float f4 = Attr_ReadFloat(gAttrReader, lbl_8037CF20, lbl_8037CF34);
        int i0 = Attr_ReadInt(gAttrReader, lbl_8037CF40, lbl_8037CF54);
        int i1 = Attr_ReadInt(gAttrReader, lbl_8037CF64, lbl_8037CF7C);
        int i2 = Attr_ReadInt(gAttrReader, lbl_8037CF90, lbl_8037CFA4);
        int i3 = Attr_ReadInt(gAttrReader, lbl_8037CFB0, lbl_8037CFC4);
        int i4 = Attr_ReadInt(gAttrReader, lbl_8037CFD4, lbl_8037CFF4);
        int i5 = Attr_ReadInt(gAttrReader, lbl_8037D00C, lbl_8037D028);
        int i6 = Attr_ReadInt(gAttrReader, lbl_8037D03C, lbl_8037D054);
        int i7 = Attr_ReadInt(gAttrReader, lbl_8037D068, lbl_8037D078);
        o->Setup(p, f0, f1, f2, f3, f4, i0, i1, i2, i3, i4, i5, i6, i7, arg);
    }
}
