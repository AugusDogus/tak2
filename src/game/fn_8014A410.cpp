#include "port/types.h"
extern "C" {
int sprintf(char*, const char*, ...);       // sprintf
unsigned strlen(const char*);
void TableFile__WriteToken(U32 file, const char* s, int n);     // write to a text file
}
struct Rec { F32 staticCOF, dynamicCOF, maxTurnRate, turnTimeConstant, turnDampingFactor, maxSpeed, speedTimeConstant, escapeVelocity, initialJumpThrust; S32 footEffectID, fallEffectID; };
struct Table {
    U32 file; char p4[0x28]; GP(Rec) recs;
};
// Writes record `idx` of a tuning table to the open text file as eleven formatted lines.
extern "C" void fn_8014A410(Table* t, int i)
{
    char buf[0x50];
    sprintf(buf, "staticCOF %f", t->recs[i].staticCOF);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "dynamicCOF %f", t->recs[i].dynamicCOF);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "maxTurnRate %f", t->recs[i].maxTurnRate);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "turnTimeConstant %f", t->recs[i].turnTimeConstant);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "turnDampingFactor %f", t->recs[i].turnDampingFactor);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "maxSpeed %f", t->recs[i].maxSpeed);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "speedTimeConstant %f", t->recs[i].speedTimeConstant);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "escapeVelocity %f", t->recs[i].escapeVelocity);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "initialJumpThrust %f", t->recs[i].initialJumpThrust);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "footEffectID %d", t->recs[i].footEffectID);
    TableFile__WriteToken(t->file, buf, strlen(buf));
    sprintf(buf, "fallEffectID %d", t->recs[i].fallEffectID);
    TableFile__WriteToken(t->file, buf, strlen(buf));
}
