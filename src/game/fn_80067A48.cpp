#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct DataFile { char pad[0x10]; S32 h; };
struct Lst { char pad[0x38]; S32 f38; };
struct Str20 { S32 w[5]; };
extern "C" {
extern Str20 lbl_80351CB4;   // "tables\\SurfType.tbl"
extern char lbl_8034BD84[];   // "1000"
extern char lbl_80351CC8[];   // "asphalt"
extern char lbl_80351CD0[];   // "guardian_idle"
extern char lbl_80351CE0[];   // "guardian_return"
extern char lbl_80351CF0[];   // "shot_curve"
extern char lbl_80351CFC[];   // "camera"
extern char lbl_80351D04[];   // "target"
extern char lbl_80351D0C[];   // "Acamera"
extern char lbl_80351D14[];   // "Atarget"
extern char lbl_80351D1C[];   // "Bcamera"
extern char lbl_80351D24[];   // "Btarget"
extern char lbl_80351D2C[];   // "Atiki"
extern char lbl_80351D34[];   // "emit_"
extern char lbl_80351D3C[];   // "treecurve"
extern char lbl_80351D48[];   // "rail"
extern char lbl_80351D50[];   // "TheRightWay"
extern char lbl_80351D5C[];   // "ppath"
extern char lbl_80351D64[];   // "path_openshot"
extern char lbl_80351D74[];   // "path"
extern char lbl_80351D7C[];   // "AnmlBound"
extern char lbl_80351D88[];   // "charge"
extern char lbl_80351D90[];   // "holojon"
extern char lbl_80351D98[];   // "squirrel"
extern char lbl_80351DA4[];   // "bear"
extern char lbl_80351DAC[];   // "Boulder"
extern char lbl_80351DB4[];   // "platform"
extern char lbl_80351DC0[];   // "water"
extern char lbl_80351DC8[];   // "GM-"
extern char lbl_80351DCC[];   // "GM_"
extern DataFile gDataPath;     // level data file
extern Lst lbl_803D617C;
extern GP(char) gCollision;
extern GP(char) gWorldObj410;
extern GP(char) gSurfaceMaterials;
extern GP(char) gSurfaces;
extern S32 lbl_804057B4;
int fn_80067FA8(char*, char*);
char* CWorld_GetLevelDir(char*);
int strcat(char*, char*);   // strcat
int fn_801CB330(DataFile*, char*, int);
int fn_8021C004(char*, int);
void fn_80256EBC(char*, int, char*);
int SurfacePairMap__Build(char*, char*);
void fn_80248C88(char*, char*);
int dblFindSection(int, char*, int, int);
void fn_8026C008(void);
char* GetPathMgr(void);
int fn_8026C088(char*, char*, int, int);
int fn_8026C1F0(char*, int);
void fn_80278358(Lst*);
}
#define Name(s, bit, kind) fn_8026C088(GetPathMgr(), s, bit, kind)

// Load the level's data file and surface table, then register the object-name prefixes the level
// type (+0x3a0 -> +0x4) uses (cameras, targets, paths, creatures...) with their flag bits, plus
// the common ones (platform, water, GM-/GM_ markers, path). Returns 0 if the file fails to load.
extern "C" int fn_80067A48(char* o)
{
    char path[0x100];
    fn_80067FA8(o, path);
    strcat(path, CWorld_GetLevelDir(o));
    if (!fn_801CB330(&gDataPath, path, 0) || !fn_8021C004(gCollision, gDataPath.h))
        return 0;
    char tbl[0x100];
    *(Str20*)tbl = lbl_80351CB4;
    fn_80256EBC(gSurfaces, gDataPath.h, tbl);
    SurfacePairMap__Build(gSurfaceMaterials, gSurfaces);
    fn_80248C88(gWorldObj410, lbl_80351CC8);
    lbl_804057B4 = dblFindSection(0x203, lbl_8034BD84, gDataPath.h, 0);
    fn_8026C008();
    switch (F(int, F(char*, o, 0x3a0), 4)) {
    case 0xc:
        Name(lbl_80351CD0, 0x20, 2);
        Name(lbl_80351CE0, 0x40, 2);
        Name(lbl_80351CF0, 0x80, 1);
        break;
    case 2: case 8: case 0x15: case 0x26: case 0x27:
        Name(lbl_80351CFC, 0x20, 1);
        Name(lbl_80351D04, 0x40, 1);
        Name(lbl_80351D0C, 0x80, 1);
        Name(lbl_80351D14, 0x100, 1);
        Name(lbl_80351D1C, 0x200, 1);
        Name(lbl_80351D24, 0x400, 1);
        Name(lbl_80351D2C, 0x800, 1);
        Name(lbl_80351D34, 0x1000, 1);
        break;
    case 0x1c:
        Name(lbl_80351D3C, 0x20, 1);
        break;
    case 0x19: case 0x1a: case 0x1b:
        Name(lbl_80351D48, 0x20, 1);
        Name(lbl_80351D50, 0x40, 1);
        break;
    case 0x1e:
        Name(lbl_80351D50, 0x20, 1);
        Name(lbl_80351D5C, 0x40, 1);
        break;
    case 0x2a:
        Name(lbl_80351D64, 0x20, 1);
        break;
    case 0x2c: case 0x2e: case 0x2f: case 0x31:
        Name(lbl_80351D74, 0x20, 1);
        Name(lbl_80351D7C, 0x40, 1);
        break;
    case 0xa: case 0xb:
        Name(lbl_80351D74, 0x20, 1);
        Name(lbl_80351D88, 0x40, 1);
        break;
    case 0x30:
        Name(lbl_80351D74, 0x20, 1);
        Name(lbl_80351D90, 0x40, 1);
        break;
    case 0xf: case 0x11: case 0x14:
        Name(lbl_80351CFC, 0x20, 1);
        Name(lbl_80351D04, 0x40, 1);
        Name(lbl_80351D0C, 0x80, 1);
        Name(lbl_80351D14, 0x100, 1);
        Name(lbl_80351D1C, 0x200, 1);
        Name(lbl_80351D24, 0x400, 1);
        Name(lbl_80351D98, 0x800, 1);
        Name(lbl_80351DA4, 0x1000, 1);
        Name(lbl_80351DAC, 0x2000, 1);
        break;
    }
    Name(lbl_80351DB4, 1, 1);
    Name(lbl_80351DC0, 2, 1);
    Name(lbl_80351DC8, 4, 1);
    Name(lbl_80351DCC, 8, 1);
    Name(lbl_80351D74, 0x10, 1);
    fn_8026C1F0(GetPathMgr(), lbl_804057B4);
    fn_80278358(&lbl_803D617C);
    lbl_803D617C.f38 = 0;
    return 1;
}
