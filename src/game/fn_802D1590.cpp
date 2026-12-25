#include "port/types.h"
struct Track { char d[0x30]; };          // animated value
struct TrackRow { Track t[8]; };
struct TrackPair { Track a, b; };
struct Tracks {
    Track t0;
    char pad30[4];
    Track t34, t64, t94, tc4, tf4, t124, t154, t184, t1b4, t1e4, t214, t244, t274, t2a4, t2d4, t304, t334, t364, t394;
    TrackRow rows[4];                    // +0x3c4
    TrackPair pairs[4];                  // +0x9c4
};
struct ValueRow { F32 v[8]; };
struct ValuePair { F32 a, b; };
struct Values {
    char pad[0x18];
    F32 v18[3];
    F32 v24, v28, v2c, v30, v34, v38, v3c, v40, v44, v48, v4c, v50, v54, v58, v5c, v60, v64, v68, v6c;
    ValueRow rows[4];                    // +0x70
    ValuePair pairs[4];                  // +0xf0
};
extern "C" {
void fn_802C76F8(Track*, F32*);
void fn_802C6C60(Track*, F32*);
}
// Bind every track to the value it animates.
extern "C" void fn_802D1590(Tracks* o, Values* v)
{
    if (!v) return;
    fn_802C76F8(&o->t0, v->v18);
    fn_802C6C60(&o->t34, &v->v24);
    fn_802C6C60(&o->t64, &v->v28);
    fn_802C6C60(&o->t94, &v->v2c);
    fn_802C6C60(&o->tc4, &v->v30);
    fn_802C6C60(&o->tf4, &v->v34);
    fn_802C6C60(&o->t124, &v->v38);
    fn_802C6C60(&o->t244, &v->v50);
    fn_802C6C60(&o->t274, &v->v54);
    fn_802C6C60(&o->t2a4, &v->v58);
    fn_802C6C60(&o->t2d4, &v->v5c);
    fn_802C6C60(&o->t304, &v->v60);
    fn_802C6C60(&o->t334, &v->v64);
    fn_802C6C60(&o->t364, &v->v68);
    fn_802C6C60(&o->t394, &v->v6c);
    fn_802C6C60(&o->t214, &v->v4c);
    fn_802C6C60(&o->t154, &v->v3c);
    fn_802C6C60(&o->t184, &v->v40);
    fn_802C6C60(&o->t1b4, &v->v44);
    fn_802C6C60(&o->t1e4, &v->v48);
    for (int i = 0; i < 4; i++) {
        fn_802C6C60(&o->rows[i].t[0], &v->rows[i].v[0]);
        fn_802C6C60(&o->rows[i].t[1], &v->rows[i].v[1]);
        fn_802C6C60(&o->rows[i].t[2], &v->rows[i].v[2]);
        fn_802C6C60(&o->rows[i].t[3], &v->rows[i].v[3]);
        fn_802C6C60(&o->rows[i].t[4], &v->rows[i].v[4]);
        fn_802C6C60(&o->rows[i].t[5], &v->rows[i].v[5]);
        fn_802C6C60(&o->rows[i].t[6], &v->rows[i].v[6]);
        fn_802C6C60(&o->rows[i].t[7], &v->rows[i].v[7]);
        fn_802C6C60(&o->pairs[i].a, &v->pairs[i].a);
        fn_802C6C60(&o->pairs[i].b, &v->pairs[i].b);
    }
}
