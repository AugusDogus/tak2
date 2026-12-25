#include "port/types.h"
extern "C" char lbl_8036E628[];
extern "C" S32 lbl_8040511C;
extern "C" GP(char) gAvatarSurfaceTypes;
extern "C" GP(char) lbl_80406414;
extern "C" GP(char) lbl_80406418;
extern "C" GP(char) lbl_8040513C;
extern "C" GP(char) gSurfaces;
extern "C" char* fn_801CE078(void*);
extern "C" void fn_801CE17C(char*, const char*);
extern "C" char* fn_8011D528(void*);
extern "C" int fn_8011D5B8(char*, char*, char*);
extern "C" char* fn_80149CE4(void*);
extern "C" void fn_801CEB18(char*, char*);
extern "C" void fn_801CE824(char*, const char*);
extern "C" void fn_8014A70C(char*);
struct Owner;
typedef void (Owner::*Method)();
struct Callback { GP(char) vt; GP(Owner) owner; Method fn; Callback() { vt = lbl_8036E628; owner = 0; fn = 0; } };
struct Surf { S32 f0; char p4[0x74]; Callback done; S32 f88; };
inline void* operator new(unsigned, void* p) { return p; }
extern "C" Surf* fn_8011C8FC(Surf* p)
{
    new (&p->done) Callback;
    p->f0 = 0;
    p->f88 = 0;
    if (!lbl_8040511C) {
        gAvatarSurfaceTypes = fn_801CE078(operator new(0xc));
        fn_801CE17C(gAvatarSurfaceTypes, "tables\\AvaType.tbl");
        lbl_80406414 = fn_8011D528(operator new(0x24));
        fn_8011D5B8(lbl_80406414, gAvatarSurfaceTypes, gSurfaces);
        lbl_8040513C = lbl_80406418 = fn_80149CE4(operator new(0x30));
        fn_801CEB18(lbl_80406414, lbl_80406418);
        fn_801CE824(lbl_80406414, "tables\\AvaSurf.tbd");
        fn_8014A70C(lbl_80406418);
    }
    lbl_8040511C++;
    return p;
}
