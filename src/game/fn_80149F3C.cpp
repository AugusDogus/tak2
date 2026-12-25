#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034E610[];
extern char lbl_8035DF9C[];
extern char lbl_803634D8[];
extern char lbl_803634E4[];
extern char lbl_803634F0[];
extern char lbl_803634FC[];
extern char lbl_80363510[];
extern char lbl_80363524[];
extern char lbl_80363530[];
extern char lbl_80363544[];
extern char lbl_80363554[];
extern char lbl_80363568[];
extern char lbl_80363578[];
int strcasecmp(char*, const char*);
int fn_801CEB2C(char*, char*, int);
int sscanf(const char*, const char*, ...);
}
// Read one "key value" attribute of a table row: `name` selects the field of entry idx (0x2c bytes)
// at p+0x2c, the value is the next token of the script stream (p+0).
extern "C" int fn_80149F3C(char* p, char* name, int idx) {
    char buf[0x50];
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
    float f6;
    float f7;
    float f8;
    int i9;
    int i10;
    if (strcasecmp(name, lbl_803634D8) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f0) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x0) = f0;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_803634E4) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f1) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x4) = f1;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_803634F0) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f2) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x8) = f2;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_803634FC) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f3) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0xc) = f3;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363510) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f4) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x10) = f4;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363524) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f5) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x14) = f5;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363530) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f6) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x18) = f6;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363544) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f7) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x1c) = f7;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363554) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8035DF9C, &f8) == 1) {
                F(float, F(char*, p, 0x2c), idx * 0x2c + 0x20) = f8;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363568) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8034E610, &i9) == 1) {
                F(int, F(char*, p, 0x2c), idx * 0x2c + 0x24) = i9;
                return 1;
            }
        }
    } else if (strcasecmp(name, lbl_80363578) == 0) {
        if (fn_801CEB2C(F(char*, p, 0), buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8034E610, &i10) == 1) {
                F(int, F(char*, p, 0x2c), idx * 0x2c + 0x28) = i10;
                return 1;
            }
        }
    }
    return 0;
}
