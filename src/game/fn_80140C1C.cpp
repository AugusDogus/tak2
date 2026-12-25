#include "port/types.h"
extern "C" GP(char) gSurfaces; extern "C" GP(char) gAvatarSurfaceTypes;
extern "C" int EnumTable__ResolveName(char*, char*, int, int);
#define U(G, a, b) PORT_F(S32, p, b) = EnumTable__ResolveName(G, p + a, PORT_F(S32, p, b), 0x14)
extern "C" void fn_80140C1C(char* p) { U(gSurfaces, 0x4b0, 0x4c4); U(gAvatarSurfaceTypes, 0x8, 0x1c); U(gAvatarSurfaceTypes, 0x74, 0x88); U(gAvatarSurfaceTypes, 0xe0, 0xf4); U(gAvatarSurfaceTypes, 0x14c, 0x160); U(gAvatarSurfaceTypes, 0x1b8, 0x1cc); U(gAvatarSurfaceTypes, 0x368, 0x37c); U(gAvatarSurfaceTypes, 0x224, 0x238); U(gAvatarSurfaceTypes, 0x290, 0x2a4); U(gAvatarSurfaceTypes, 0x2fc, 0x310); U(gAvatarSurfaceTypes, 0x3d4, 0x3e8); }
