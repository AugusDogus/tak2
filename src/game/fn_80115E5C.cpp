#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int sprintf(char*, const char*, ...);              // sprintf
int AvatarVoice__Say(char*, char*, int, float);            // play a named animation on the rider
extern const char lbl_8035FAF8[];                     // "jib_%s"
extern const char lbl_8035FB00[];                     // "jbv_%s"
extern const char lbl_8035FB08[];                     // "TLA_%s"
extern const char lbl_8035FB10[];                     // "flo_%s"
extern const char lbl_8035FB18[];                     // "fau_%s"
extern const char lbl_8035FB20[];                     // "dju_%s"
extern const char lbl_8035FB28[];                     // "loc_%s"
}
struct Hud { char pad[0xf4]; S32 zone[1]; };          // zone kind per level
extern Hud* gGame;                             // HUD
// Plays a rider animation named after the level's zone (jib_/jbv_/TLA_/flo_/fau_/dju_/loc_ prefix); for other
// zones the plain name is tried first. Falls back to the prefixed name, then to the plain one. Always returns 1.
// (The original passes the never-written prefixed buffer for the fallback of an unknown zone.)
extern "C" int fn_80115E5C(char* o, char* name, float t)
{
    S32 r = 0;
    char buf[0x40];
    switch (gGame->zone[F(S32, o, 0x60fc)]) {
    case 4: sprintf(buf, lbl_8035FAF8, name); break;
    case 2: sprintf(buf, lbl_8035FB00, name); break;
    case 8: sprintf(buf, lbl_8035FB08, name); break;
    case 5: sprintf(buf, lbl_8035FB10, name); break;
    case 6: sprintf(buf, lbl_8035FB18, name); break;
    case 7: sprintf(buf, lbl_8035FB20, name); break;
    case 3: sprintf(buf, lbl_8035FB28, name); break;
    default: r = AvatarVoice__Say(o + 0x6394, name, 1, t); break;
    }
    if (r == 0) {
        if (AvatarVoice__Say(o + 0x6394, buf, 1, t) == 0) AvatarVoice__Say(o + 0x6394, name, 1, t);
    }
    return 1;
}
