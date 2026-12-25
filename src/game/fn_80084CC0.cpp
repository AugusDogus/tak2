#include "port/types.h"
extern "C" {
extern char lbl_8034B96C[];
extern char lbl_8034BA74[];
extern char lbl_80350010[];
extern char lbl_8035001C[];
extern char lbl_80350028[];
extern char lbl_80350034[];
extern char lbl_80353EE4[];
extern char lbl_80354DC8[];
extern char lbl_80354DD0[];
extern char lbl_80354DD8[];
extern char lbl_80354DE0[];
extern char lbl_80354DEC[];
extern char lbl_80354DF4[];
extern char lbl_80354DFC[];
extern char lbl_80354E04[];
extern char lbl_80354E0C[];
extern char lbl_80354E14[];
extern char lbl_80354E18[];
extern char lbl_80354E20[];
extern char lbl_80354E28[];
extern char lbl_80354E30[];
extern char lbl_80354E38[];
extern char lbl_80354E40[];
extern char lbl_80354E4C[];
extern char lbl_80354E54[];
extern char lbl_80354E60[];
extern char lbl_80354E68[];
int CActor_GetBoneMatrix(char*, char*, unsigned char*);
}
// Bone index of a named body part (part 3 falls back to a second name; part 6 uses the object's own name).
extern "C" unsigned char fn_80084CC0(char* o, char* m, int part)
{
    unsigned char out = 0;
    switch (part) {
    case 0:
        CActor_GetBoneMatrix(m, lbl_80350028, &out);
        break;
    case 1:
        CActor_GetBoneMatrix(m, lbl_80350034, &out);
        break;
    case 5:
        CActor_GetBoneMatrix(m, lbl_80354DC8, &out);
        break;
    case 2:
        CActor_GetBoneMatrix(m, lbl_80354DD0, &out);
        break;
    case 14:
        CActor_GetBoneMatrix(m, lbl_80354DD8, &out);
        break;
    case 3:
        CActor_GetBoneMatrix(m, lbl_80354DE0, &out);
        if (out == 0) CActor_GetBoneMatrix(m, lbl_80354DEC, &out);
        break;
    case 4:
        CActor_GetBoneMatrix(m, lbl_8034BA74, &out);
        break;
    case 6:
        CActor_GetBoneMatrix(m, o + 0x10, &out);
        break;
    case 7:
        CActor_GetBoneMatrix(m, lbl_80354DF4, &out);
        break;
    case 8:
        CActor_GetBoneMatrix(m, lbl_8034B96C, &out);
        break;
    case 9:
        CActor_GetBoneMatrix(m, lbl_80354DFC, &out);
        break;
    case 10:
        CActor_GetBoneMatrix(m, lbl_80354E04, &out);
        break;
    case 11:
        CActor_GetBoneMatrix(m, lbl_80354E0C, &out);
        break;
    case 13:
        CActor_GetBoneMatrix(m, lbl_80354E14, &out);
        break;
    case 12:
        CActor_GetBoneMatrix(m, lbl_80354E18, &out);
        break;
    case 18:
        CActor_GetBoneMatrix(m, lbl_80354E20, &out);
        break;
    case 19:
        CActor_GetBoneMatrix(m, lbl_8035001C, &out);
        break;
    case 20:
        CActor_GetBoneMatrix(m, lbl_80350010, &out);
        break;
    case 16:
        CActor_GetBoneMatrix(m, lbl_80350034, &out);
        break;
    case 21:
        CActor_GetBoneMatrix(m, lbl_80354E28, &out);
        break;
    case 22:
        CActor_GetBoneMatrix(m, lbl_80354E30, &out);
        break;
    case 15:
        CActor_GetBoneMatrix(m, lbl_80354E38, &out);
        break;
    case 17:
        CActor_GetBoneMatrix(m, lbl_80354E40, &out);
        break;
    case 23:
        CActor_GetBoneMatrix(m, lbl_80354E4C, &out);
        break;
    case 25:
        CActor_GetBoneMatrix(m, lbl_80354E54, &out);
        break;
    case 26:
        CActor_GetBoneMatrix(m, lbl_80353EE4, &out);
        break;
    case 27:
        CActor_GetBoneMatrix(m, lbl_80354E60, &out);
        break;
    case 28:
        CActor_GetBoneMatrix(m, lbl_80354E68, &out);
        break;
    }
    return out;
}
