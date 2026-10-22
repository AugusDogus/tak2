#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" int fn_800AA44C(char*); extern "C" int fn_800AA468(char*); extern "C" int fn_800AA4A0(char*);
extern "C" void fn_801CA6EC(char*, int, int, int, char*); extern "C" void fn_801CA81C(char*, int, int, char*, int); extern "C" void fn_801CA8D4(char*, int, int, char*);
extern "C" void fn_800AB580(char* p, int m) { if (!(PORT_F(U32, p, 0x538) & 0x38)) return; int id; switch (m) { case 0: id = fn_800AA44C(p); break; case 1: id = fn_800AA468(p); break; default: id = 0; break; } if (!id) return; U32 f = PORT_F(U32, p, 0x538); if (f & 0x10) fn_801CA6EC(lbl_803D5340, id, fn_800AA4A0(p), PORT_F(S32, p, 0x4f4), p + 0x194); else if (f & 0x20) fn_801CA81C(lbl_803D5340, id, fn_800AA4A0(p), p, PORT_F(S32, p, 0x4f4)); if (PORT_F(U32, p, 0x538) & 8) fn_801CA8D4(lbl_803D5340, id, fn_800AA4A0(p), p); }
