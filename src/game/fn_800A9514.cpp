#include "port/types.h"
struct V3 { F32 x, y, z; };
struct M33 { F32 m[9]; };
struct M44 { F32 m[16];
  void SetRot(const M33& s) { m[0] = s.m[0]; m[1] = s.m[1]; m[2] = s.m[2]; m[3] = 0.0f; m[4] = s.m[3]; m[5] = s.m[4]; m[6] = s.m[5]; m[7] = 0.0f; m[8] = s.m[6]; m[9] = s.m[7]; m[10] = s.m[8]; m[11] = 0.0f; m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f; }
  void SetPos(const V3& t) { m[12] = t.x; m[13] = t.y; m[14] = t.z; } };
struct Model { char pad[0x10]; M44 mtx; };
struct O { char pad[0x80]; GP(Model) model; char p2[0x414 - 0x84]; S32 on; char p3[0x46c - 0x418]; V3 pos; M33 rot; };
extern "C" void fn_800A9514(O* p) { if (!p->on) return; p->model->mtx.SetRot(p->rot); p->model->mtx.SetPos(p->pos); }
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x414=0,a1+0x418=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x414=1,a1+0x418=0,a1+0x80=0x92100000
