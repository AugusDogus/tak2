#include "port/types.h"
extern "C" char gAttrReader[];
extern "C" char lbl_8035B298[];
extern "C" char lbl_8035B3BC[];
extern "C" void fn_801E1DFC(char*);
extern "C" void AttribReader_BeginSection(char*, char*);
extern "C" int Attr_ReadInt(char*, char*, char*);
extern "C" void fn_800AD504(char* p) { if (PORT_F(S32, p, 0x264)) { fn_801E1DFC(gAttrReader); AttribReader_BeginSection(gAttrReader, lbl_8035B298); PORT_F(S32, p, 0x47c) = Attr_ReadInt(gAttrReader, lbl_8035B3BC, lbl_8035B3BC); } }
