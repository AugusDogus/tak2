// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8035D8CC[], lbl_8035D8D8[];     // debris model / effect names
extern char lbl_8035DA88[];              // sound event name
void fn_800E7E38(char*, Vec3f*, Vec3f*, F32*, char*, char*, float, float, float, float, float, float);   // in a2=3 a3=3 a4=9   spawn debris
void fn_8023AF58(void*, float);          // fade out over a time
}
struct Voice { char pad[0xc]; VS1(a) virtual void Event(const char* name); };
// Breaks the thrown object (s): it disappears at once, its velocity (+0x64) is cut to a thousandth, debris is
// spawned at its position with that velocity and its orientation (+0x40), and its voice (+0xa8) gets the break
// event.
extern "C" void fn_800E7CA0(char* s)
{
    fn_8023AF58(s, 0.0f);
    F(F32, s, 0x64) = F(F32, s, 0x64) * 0.001f;
    F(F32, s, 0x68) = F(F32, s, 0x68) * 0.001f;
    F(F32, s, 0x6c) = F(F32, s, 0x6c) * 0.001f;
    Vec3f pos = F(Vec3f, s, 0x34);
    Vec3f vel = F(Vec3f, s, 0x64);
    F32 m[9];
    for (int i = 0; i < 9; i++) m[i] = F(F32, s, 0x40 + i * 4);
    fn_800E7E38(s, &pos, &vel, m, lbl_8035D8CC, lbl_8035D8D8, 0.5f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f);
    F(GP(Voice), s, 0xa8)->Event(lbl_8035DA88);
}
