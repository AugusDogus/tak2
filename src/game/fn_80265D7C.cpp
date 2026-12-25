// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80264A80=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_802648D4(void*, int, float);
int fn_8026491C(void*, int, float);
int fn_8026422C(void*, int, float);
int fn_80264274(void*, int, float);
int fn_802649BC(void*, int);
int fn_80264A80(void*, int);
void fn_801B77D8(const char*, ...);
void fn_8026A5CC(int, int);
int fn_8020CB54(int, int);
void fn_8026410C(void*, int, void*);
int fn_802642BC(void*, int, float);
typedef struct EnvSource {
    char pad[0x20];
    S32 voice;
    char pad2[4];
    GP(char) vt;
    char pad3[8];
    F32 pos[3];
    F32 f40, f44, f48, f4c, f50;
    S32 minTime, maxTime, nextTime;
} EnvSource;
}
static inline int IsPlaying(EnvSource* s) { return s->voice != 0; }
static inline int HasTimes(EnvSource* s) { return s->minTime != 0 && s->maxTime != 0; }
extern "C" void fn_80265D7C(EnvSource* s, char* player, int now)
{
    if (IsPlaying(s))
        PORT_FNAT(void, (void*), s->vt, 0x1c)((char*)s + PORT_F(S16, s->vt, 0x18));
    char* vt = PORT_F(GP(char), player, 0x3c);
    s->voice = PORT_FNAT(int, (void*, void*), vt, 0x14)(player + PORT_F(S16, vt, 0x10), s);
    fn_802648D4(player, s->voice, s->f44);
    fn_8026491C(player, s->voice, s->f48);
    fn_8026422C(player, s->voice, s->f4c);
    fn_80264274(player, s->voice, s->f50);
    fn_8026410C(player, s->voice, s->pos);
    fn_802642BC(player, s->voice, s->f40);
    fn_802649BC(player, s->voice);
    if (fn_80264A80(player, s->voice) == 0) {
        if (!HasTimes(s)) {
            s->minTime = 5000;
            s->maxTime = 10000;
            fn_801B77D8("Set a min/max trigger time for unlooped source %s [%d %d]\n", s, 5000, 10000);
        }
    }
    int looped = fn_80264A80(player, s->voice);
    if (looped == 0) {
        if (s->voice != 0)
            fn_8026A5CC(s->voice, 3);
        s->voice = looped;
    }
    if (HasTimes(s))
        s->nextTime = now + fn_8020CB54(s->minTime, s->maxTime);
}
