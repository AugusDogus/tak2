#include "port/types.h"
#include "math/vec.h"
extern "C" int CActor_GetBoneMatrixAlt(char*, const char*);
extern "C" Vec3f CActor_GetBonePos(char*, int);
extern "C" char lbl_80354E14[];
extern "C" char lbl_80350034[];
extern "C" void fn_8017D44C(char* p) {
    switch (PORT_F(S32, p, 0x194)) {
    case 13: {
        char* o = PORT_F(GP(char), p, 0);
        PORT_F(Vec3f, p, 0x178) = CActor_GetBonePos(o, CActor_GetBoneMatrixAlt(o, lbl_80354E14));
        break;
    }
    case 1: {
        char* o = PORT_F(GP(char), p, 0);
        PORT_F(Vec3f, p, 0x178) = CActor_GetBonePos(o, CActor_GetBoneMatrixAlt(o, lbl_80350034));
        break;
    }
    }
    if (PORT_F(GP(char), p, 0x198)) PORT_F(Vec3f, PORT_F(GP(char), p, 0x198), 0x10) = PORT_F(Vec3f, p, 0x178);
}
