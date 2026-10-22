// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_8029F1D4(int);                                                         // select the quad texture set
S32 fn_800F0F1C(int);                                                          // texture of marker i
void fn_800F0B7C(char* h, char* e, Vec3f* verts, Vec2f* uvs);                  // out a3=12 a4=8   (frame quad)
void fn_800F0C84(char* h, char* e, Vec3f* verts, Vec2f* uvs);                  // out a3=12 a4=8   (bar quad)
void fn_800F0D40(char* h, char* e, Vec3f* verts, Vec2f* uvs);                  // out a3=12 a4=8   (marker quad)
void* fn_8029F2E4(S32, int, int, int, Vec3f*, Vec2f*, int*, int);             // in a5=12 a6=8   create a screen quad
void fn_8029F8BC(void*, int);                                                  // quad alpha
extern const float lbl_8035E320[];                                             // 200
extern const float lbl_8035E324[];                                             // 30
}
// Builds the three screen quads of a HUD meter (+0x28 frame, +0x2c bar, +0x30 marker) at the default size 200 x 30
// (+4, +8) from the quad shapes computed by the three helpers; the frame starts invisible, the others half transparent.
extern "C" void fn_800F0FB8(char* h)
{
    fn_8029F1D4(F(S32, h, 0));
    F(F32, h, 4) = lbl_8035E320[0];
    F(F32, h, 8) = lbl_8035E324[0];
    S32 tex = fn_800F0F1C(0);
    Vec3f verts[4];
    Vec2f uvs[4];
    char* e = h + 4;
    fn_800F0B7C(h, e, verts, uvs);
    F(GP(void), h, 0x28) = fn_8029F2E4(1, 0x8000, 0x2000, 0x408, verts, uvs, 0, -1);
    fn_800F0C84(h, e, verts, uvs);
    F(GP(void), h, 0x2c) = fn_8029F2E4(0, 0x8000, 0x2001, 0x408, verts, uvs, 0, -1);
    fn_800F0D40(h, e, verts, uvs);
    F(GP(void), h, 0x30) = fn_8029F2E4(tex, 0x8000, 0x2002, 0x408, verts, uvs, 0, -1);
    fn_8029F8BC(F(GP(void), h, 0x28), 0);
    fn_8029F8BC(F(GP(void), h, 0x2c), 0x7f);
    fn_8029F8BC(F(GP(void), h, 0x30), 0x7f);
}
