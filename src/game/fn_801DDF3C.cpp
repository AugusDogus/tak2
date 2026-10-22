// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9DC[], lbl_8037C9E0[];
extern F32 lbl_80406F68;   // pi
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
void fn_801F8B64(char* g);
float fn_8018CF54(float x);
float fn_801FCC18(char* g, float len, float f);
void fn_801FCC98(char* t);
float fn_8018C24C(float x, float z);
int fn_801FB248(char* t, int z, float yaw, float f);
void fn_802AB564(void* o, int ch, int v);
}
// Aims the owner's target (+0x584) at a point (channel x/z, y = default; or the entry's position when it has one): sets its source and first slot, computes the distance and heading to the point, runs fn_801FB248, clears the target again and sets the channel to the result.
extern "C" void fn_801DDF3C(char* o, int ch)
{
    Vec3f P;
    Vec3f* pp = &P;
    char* p25 = fn_801D5FBC(o, ch, 1);
    float f30 = fn_802AB6B8(o, ch);
    pp->z = fn_802AB6B8(o, ch);
    P.x = fn_802AB6B8(o, ch);
    char* e27 = fn_801D5FBC(o, ch, 1);
    float k = lbl_8037C9DC[0];
    pp->y = k;
    if (e27) P = PORT_F(Vec3f, e27, 0x34);
    char* G = PORT_F(char*, o, 0xc8);
    Vec3f* pos = (Vec3f*)(G + 0x34);
    fn_801F8B64(G);
    Vec3f d = *pos - P;
    float dist = fn_8018CF54(d.x * d.x + d.z * d.z);
    f30 = fn_801FCC18(G, dist, f30);
    char* t = PORT_F(char*, G, 0x584);
    PORT_F(char*, t, 8) = e27;
    fn_801FCC98(t);
    PORT_F(char*, PORT_F(char*, G, 0x584), 0x3c) = p25;
    fn_801FCC98(PORT_F(char*, G, 0x584));
    float z = P.z - pos->z;
    float x = P.x - pos->x;
    float r;
    if (z == k) {
        if (x == k) r = k;
        else if (x <= k) r = -lbl_80406F68 * lbl_8037C9E0[0];
        else r = lbl_80406F68 * lbl_8037C9E0[0];
    } else {
        r = fn_8018C24C(x, z);
    }
    int h = fn_801FB248(PORT_F(char*, G, 0x584), 0, r, f30);
    PORT_F(S32, PORT_F(char*, G, 0x584), 8) = 0;
    fn_801FCC98(PORT_F(char*, G, 0x584));
    PORT_F(S32, PORT_F(char*, G, 0x584), 0xc) = 0;
    PORT_F(S32, PORT_F(char*, G, 0x584) + 0x3c, 0) = 0;
    fn_801FCC98(PORT_F(char*, G, 0x584));
    fn_802AB564(o, ch, h);
}
