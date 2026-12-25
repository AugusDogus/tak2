#include "port/types.h"
struct Player { char p0[0x22c]; char vars[4]; };
struct Refs {
    char p0[0x30];
    GP(char) f30;
    GP(char) f34;
    char p38[0xac];
    GP(char) fe4;
};
struct State {
    GP(Player) pl;
    char p4[4];
    Refs refs;
    char pf0[0x14];
    char f104[0x10];
    char f114[0x10];
    char f124[0x10];
    F32 f134, f138, f13c, f140, f144, f148, f14c, f150, f154, f158, f15c;
    F32 f160, f164, f168, f16c, f170, f174, f178, f17c, f180, f184, f188;
};
extern "C" void AvatarConfig__RegisterFloatSetting(char* tbl, F32* slot, const char* name, float def, float min, float max, int flag);
// Squirrel updraft (glide) state setup: three internal pointers and the state's 21 tuning variables (name, default, range) registered
// in the player's variable table (player + 0x22c); flag 1 marks the ones saved with the state.
extern "C" void fn_80156FA4(State* s)
{
    Refs* r = &s->refs;
    r->f30 = s->f114;
    r->f34 = s->f124;
    r->fe4 = s->f104;
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f134, "SquirrelUpdraftMaxPitch", 45.0f, 0.0f, 90.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f138, "SquirrelUpdraftUpdraftScale", 0.1f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f13c, "SquirrelUpdraftPitchTimeConstant", 0.05f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f140, "SquirrelUpdraftMaxTurnRate", 6.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f144, "SquirrelUpdraftVerticalTimeConstant", 0.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f14c, "SquirrelUpdraftMinForwardThrust", 5.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f150, "SquirrelUpdraftHorizontalTimeConstant", 0.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f154, "SquirrelUpdraftTurnTimeConstant", 0.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f15c, "SquirrelUpdraftInducedDragCoefficient", 3.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f158, "SquirrelUpdraftParasiticDragCoefficient", 0.5f, 0.0f, 1.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f160, "SquirrelUpdraftLiftCoefficient", 0.5f, 0.0f, 1.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f164, "SquirrelUpdraftNeutralPitch", 10.0f, -45.0f, 45.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f168, "SquirrelUpdraftInverseMassKG", 1.0f, 0.1f, 100.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f16c, "SquirrelUpdraftMaxAOA", 15.0f, 10.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f170, "SquirrelUpdraftLiftCoefficientSlope", 0.1f, 0.05f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f174, "SquirrelUpdraftSRho", 1.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f178, "SquirrelUpdraftGravity", 9.8f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f17c, "SquirrelUpdraftLiftMinimum", 2.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f180, "SquirrelUpdraftOutsideOfEnvelopeFactor", 10.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f184, "SquirrelUpdraftMaxDescent", -6.0f, 0.0f, -20.0f, 1);
    AvatarConfig__RegisterFloatSetting(s->pl->vars, &s->f188, "SquirrelUpdraftfixAscent", 1.35f, 1.0f, 2.0f, 1);
}
