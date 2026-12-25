#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_801E1DFC(void*);                                     // ini: back to the root section
void AttribReader_BeginSection(void*, const char*);                        // ini: select section
float Attr_ReadFloat(char*, const char*, const char*);          // ini: float value
extern char gAttrReader[];                                  // settings/ini reader
extern const char lbl_8035B298[];                            // "voltrigger_info"
extern const char lbl_8035B34C[];                            // "triggerdelay"
extern const char lbl_8035B35C[];                            // "maxrisespeed"
extern const char lbl_8035B36C[];                            // "acceleration"
extern const char lbl_8035B37C[];                            // "activetime"
extern const float lbl_8035B388[];                           // 0
extern const float lbl_8035B38C[];                           // 21
}
struct Bounder { VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual char* Box(); };
// Volume trigger setup: the box height (max y - min y of the bounder at +0x190); when +0x264 is set, the
// voltrigger_info tuning (trigger delay +0x458, max rise speed +0x460, acceleration +0x464, active time +0x468) is
// read, the rise distance (+0x46c) is twice +0x398, the rest position (+0x470) remembered and the trigger sunk by
// that distance; a box lower than 21 records the shortfall at +0x444.
extern "C" void fn_800ACE6C(char* o)
{
    Bounder* b = (Bounder*)(o + 0x190);
    float top = F(F32, b->Box(), 0x14);
    float height = top - F(F32, b->Box(), 8);
    if (F(S32, o, 0x264) != 0) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, lbl_8035B298);
        F(F32, o, 0x458) = Attr_ReadFloat(gAttrReader, lbl_8035B34C, lbl_8035B34C);
        F(F32, o, 0x460) = Attr_ReadFloat(gAttrReader, lbl_8035B35C, lbl_8035B35C);
        F(F32, o, 0x464) = Attr_ReadFloat(gAttrReader, lbl_8035B36C, lbl_8035B36C);
        F(F32, o, 0x468) = Attr_ReadFloat(gAttrReader, lbl_8035B37C, lbl_8035B37C);
        Vec3f* pos = &F(Vec3f, o, 0x34);
        float rise = F(F32, o, 0x398) + F(F32, o, 0x398);
        F(F32, o, 0x46c) = rise;
        F(F32, o, 0x470) = pos->y;
        F(S32, o, 0x478) = 0;
        F(F32, o, 0x45c) = F(F32, o, 0x474) = lbl_8035B388[0];
        pos->y -= rise;
        if (!(height >= lbl_8035B38C[0])) F(F32, o, 0x444) = height - lbl_8035B38C[0];
    }
}
