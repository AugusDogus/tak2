// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=0 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Save {
    S32 ability;
    Vec3f v4, v10, v1c, v28, v34, v40, v4c, v58;
    F32 f64, f68, f6c, f70, f74, f78, f7c, f80, f84;
    S32 i88, i8c, i90, i94;
    U8 b98, b99;
    U32 on1c : 1, on20 : 1, on24 : 1, on58 : 1, onbc : 1, onc0 : 1, onc4 : 1, onc8 : 1, ond4 : 1, busy : 1, on60 : 1, on64 : 1;
};
struct Player {
    char p0[0x281c];
    S32 f281c, f2820, f2824;
    char p2828[4];
    S32 f282c; F32 f2830; Vec3f f2834; F32 f2840; Vec3f f2844;
    char p2850[8];
    S32 f2858; char p285c[4]; S32 f2860; F32 f2864; Vec3f f2868;
    char p2874[4];
    Vec3f f2878, f2884, f2890, f289c; F32 f28a8; char p28ac[4]; Vec3f f28b0;
    S32 f28bc, f28c0, f28c4, f28c8;
    char p28cc[8];
    S32 f28d4; F32 f28d8, f28dc; U8 f28e0, f28e1, p28e2[2]; F32 f28e4, f28e8;
    char p28ec[0x6c];
    S32 f2958; char p295c[4]; S32 f2960, f2964; char p2968[4]; S32 f296c; F32 f2970; S32 f2974;
};
extern "C" {
int fn_8013D230(Player*);
void fn_80138A7C(Player*);
void fn_8013D374(Player*, int);
int fn_8013CD4C(Player*);
void fn_8013D648(Player*, char*, int);
int fn_8013CD54(Player*);
}
// controller state block: save (save != 0) into / restore from the buffer b, then the derived part
extern "C" int fn_8013CD90(Player* o, char* b, int save)
{
    Save* s = (Save*)b;
    if (save) {
        s->ability = fn_8013D230(o);
        s->v4 = o->f2834;
        s->v10 = o->f2844;
        s->v1c = o->f2868;
        s->v28 = o->f2878;
        s->v34 = o->f2884;
        s->v40 = o->f2890;
        s->v4c = o->f289c;
        s->v58 = o->f28b0;
        s->f64 = o->f2830;
        s->f68 = o->f2840;
        s->f6c = o->f2864;
        s->f70 = o->f28a8;
        s->f74 = o->f28d8;
        s->f78 = o->f28dc;
        s->f7c = o->f28e4;
        s->f80 = o->f28e8;
        s->f84 = o->f2970;
        s->i88 = o->f282c;
        s->i8c = o->f2860;
        s->i90 = o->f2958;
        s->i94 = o->f296c;
        s->b98 = o->f28e0;
        s->b99 = o->f28e1;
        s->on1c = o->f281c;
        s->on20 = o->f2820;
        s->on24 = o->f2824;
        s->on58 = o->f2858;
        s->onbc = o->f28bc;
        s->onc0 = o->f28c0;
        s->onc4 = o->f28c4;
        s->onc8 = o->f28c8;
        s->ond4 = o->f28d4;
        s->busy = o->f2974 ? 1 : 0;
        s->on60 = o->f2960;
        s->on64 = o->f2964;
    } else {
        o->f2834 = s->v4;
        o->f2844 = s->v10;
        o->f2868 = s->v1c;
        o->f2878 = s->v28;
        o->f2884 = s->v34;
        o->f2890 = s->v40;
        o->f289c = s->v4c;
        o->f28b0 = s->v58;
        o->f2830 = s->f64;
        o->f2840 = s->f68;
        o->f2864 = s->f6c;
        o->f28a8 = s->f70;
        o->f28d8 = s->f74;
        o->f28dc = s->f78;
        o->f28e4 = s->f7c;
        o->f28e8 = s->f80;
        o->f2970 = s->f84;
        o->f282c = s->i88;
        o->f2860 = s->i8c;
        o->f2958 = s->i90;
        o->f296c = s->i94;
        o->f28e0 = s->b98;
        o->f28e1 = s->b99;
        o->f281c = s->on1c;
        o->f2820 = s->on20;
        o->f2824 = s->on24;
        o->f2858 = s->on58;
        o->f28bc = s->onbc;
        o->f28c0 = s->onc0;
        o->f28c4 = s->onc4;
        o->f28c8 = s->onc8;
        o->f28d4 = s->ond4;
        o->f2960 = s->on60;
        o->f2964 = s->on64;
        if (s->busy) fn_80138A7C(o);
        fn_8013D374(o, s->ability);
    }
    fn_8013D648(o, b + fn_8013CD4C(o), save);
    return fn_8013CD54(o);
}
