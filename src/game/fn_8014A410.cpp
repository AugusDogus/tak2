// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x2c=0x92100000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_FEWVALS=3
#include "port/types.h"
extern "C" {
int fn_8018E650(char*, const char*, ...);       // sprintf
unsigned fn_80190E70(const char*);
void fn_801CEB50(U32 file, const char* s, int n);     // write to a text file
}
struct Rec { F32 staticCOF, dynamicCOF, maxTurnRate, turnTimeConstant, turnDampingFactor, maxSpeed, speedTimeConstant, escapeVelocity, initialJumpThrust; S32 footEffectID, fallEffectID; };
struct Table {
    U32 file; char p4[0x28]; GP(Rec) recs;
};
// Writes record `idx` of a tuning table to the open text file as eleven formatted lines.
extern "C" void fn_8014A410(Table* t, int i)
{
    char buf[0x50];
    fn_8018E650(buf, "staticCOF %f", t->recs[i].staticCOF);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "dynamicCOF %f", t->recs[i].dynamicCOF);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "maxTurnRate %f", t->recs[i].maxTurnRate);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "turnTimeConstant %f", t->recs[i].turnTimeConstant);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "turnDampingFactor %f", t->recs[i].turnDampingFactor);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "maxSpeed %f", t->recs[i].maxSpeed);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "speedTimeConstant %f", t->recs[i].speedTimeConstant);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "escapeVelocity %f", t->recs[i].escapeVelocity);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "initialJumpThrust %f", t->recs[i].initialJumpThrust);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "footEffectID %d", t->recs[i].footEffectID);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
    fn_8018E650(buf, "fallEffectID %d", t->recs[i].fallEffectID);
    fn_801CEB50(t->file, buf, fn_80190E70(buf));
}
