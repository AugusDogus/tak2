#include "port/types.h"
extern "C" void fn_8010F194(char*, char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_80250BD4(char*, char*);
extern "C" char* fn_8010F250(char*);
extern "C" void fn_800F3780(char*, char*);
extern "C" char* CAvatar_GetMount(char*);
extern "C" char* CameraList_Find(char*, int);
extern "C" void fn_80103440(char*);
extern "C" void fn_80103000(char*, int);
extern "C" void fn_8017ABD0(char* p) { fn_8010F194(PORT_F(GP(char), p, 0), p + 8); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x2e00, 1, 1, 0, 1); fn_80250BD4(PORT_F(GP(char), p, 0), PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x538)); char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x538); fn_800F3780(q, fn_8010F250(PORT_F(GP(char), p, 0))); PORT_F(GP(char), CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)), 0x578) = PORT_F(GP(char), p, 0); char* t = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4) + 0x70; PORT_F(F32, p, 0x110) = PORT_F(F32, CameraList_Find(t, 10), 0x160); char* r = CameraList_Find(t, 0xd); fn_80103440(r); PORT_F(GP(char), r, 0x10) = PORT_F(GP(char), p, 0); fn_80103000(r, 1); }
