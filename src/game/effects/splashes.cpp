// SplashSpawner: the splashes of what falls into the water, a model with an animated texture and particles for each.
#include "game/functions.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/level.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/texture.h"
#include "game/world.h"

// The tables are indexed by the kind of the splash.
extern "C" {
GP(const char) kSplashModels[4] = { "SplashExplode", "SplashTak", "SplashSmall", "" };     // model and animation
GP(const char) kDirtySplashModels[4] = { "DirtySplashExplode", "DirtySplashTak", "DirtySplashSmall", "" };     // model in the dirty water of LEVEL_ST1D3
GP(const char) kSplashEffects[4] = { "SplashExpld", "SplashTak", "SplashSm", "LogDisturb" };     // particle effect
#ifdef WHOLE_UNIT
// Retail has 0x1B0 bytes up to the next variable: an array of 36 with four values gives them and the same static constructor.
Vec3f gSplashScales[36] = { Vec3f(2.0f, 3.0f, 2.0f), Vec3f(1.7f, 2.2f, 1.7f), Vec3f(1.0f, 1.0f, 1.0f), Vec3f(1.0f, 1.0f, 1.0f) };     // scale of the model
#else
extern Vec3f gSplashScales[36];
#endif

int FindActorType(const char* name) asm("ActorTypeIdFromName");             // without the second argument
Flags FindActorTypeCategory(const char* name) asm("ActorTypeCategoryFromName");
int GetFirstTextureSet() asm("TextureMgr__GetCurrentSet");
}

SplashSpawner::SplashSpawner() {}

SplashSpawner::~SplashSpawner() {}

extern "C" {
// Loads the models and animations of the splashes for the water of a level.
void SplashSpawner__LoadModels(SplashSpawner*, int level, int)
{
    switch (gLevels[level].water) {
    case 2:     // dirty
        dblLoad("replace\\DirtySplashExplode.dbl", 0, 0);
        dblLoad("replace\\DirtySplashTak.dbl", 0, 0);
        dblLoad("replace\\DirtySplashSmall.dbl", 0, 0);
        dblLoad("Environ\\WaterEffects\\SplashExplode.mdb", 0, 0);
        dblLoad("Environ\\WaterEffects\\SplashTak.mdb", 0, 0);
        dblLoad("Environ\\WaterEffects\\SplashSmall.mdb", 0, 0);
        break;
    case 1:     // clear
        dblLoad("replace\\SplashExplode.dbl", 0, 0);
        dblLoad("replace\\SplashTak.dbl", 0, 0);
        dblLoad("replace\\SplashSmall.dbl", 0, 0);
        dblLoad("Environ\\WaterEffects\\SplashExplode.mdb", 0, 0);
        dblLoad("Environ\\WaterEffects\\SplashTak.mdb", 0, 0);
        dblLoad("Environ\\WaterEffects\\SplashSmall.mdb", 0, 0);
        break;
    case 0:
    default:
        break;
    }
}

// Makes a splash at a point. The model fades in for 0.1 s, plays its animation and is removed after 0.5 s.
// Returns 0 if the model is not loaded or the actor cannot be created.
int SplashSpawner__Spawn(SplashSpawner*, int kind, Vec3f* pos)
{
    const char* model = gWorld->setup->level == LEVEL_ST1D3 ? (const char*)kDirtySplashModels[kind] : (const char*)kSplashModels[kind];
    if (model != 0 && model[0] != 0) {
        char path[104];
        sprintf(path, "Replace\\%s.dbl", model);
        if (dblFind(path) == 0) return 0;
        CSimple* actor = (CSimple*)CreateActorByTypeName("Splash");
        if (actor == 0) return 0;
        Mtx33 rot;
        rot.SetIdentity();
        CActor__Place(actor, pos, &rot);
        CSimple__SetName(actor, model);
        actor->Setup();
        actor->actorType = FindActorType("Splash");
        Flags category = FindActorTypeCategory("Splash");
        actor->category |= category;
        CProtagonist__DisableCollision(actor);
        actor->ts->flags |= 0x400;
        actor->ts->flags |= 0x2000;
        actor->ts->state |= kInstanceNoZWrite;
        Vec3f scale = gSplashScales[kind];
        CSimple__SetScale(actor, &scale);
        ts_Actor* ts = actor->ts;
        if (ts->textureAnim == 0) ts->textureAnim = (TextureAnim*)TextureAnim__CreateForSet((TextureSet*)GetFirstTextureSet());
        TextureAnim* anim = actor->ts->textureAnim;
        anim->uSpeed = 0.5f;
        TextureAnim__RefreshUvFlag(anim);
        char motion[100];
        sprintf(motion, "%s.mdb", (const char*)kSplashModels[kind]);
        CActor__LoadMotionFrom(actor, "Environ\\WaterEffects", motion, 0, 0, 0, 0xFFFF);
        CActor__StartAnimationById(actor, 0, 0x20, 1, 0, 0);
        CSimple__SetAlpha(actor, 0.0f);
        CSimple__AlphaToTarget(actor, 1.0f, 0.1f, 0);
        actor->fadeOutTime = 0.1f;
        CSimple__SetFadeOutBeforeRemoval(actor, 1);
        CActor__MarkForDeath(actor, 0.5f);
    }
    ParticleEffect__Spawn(kSplashEffects[kind], pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    return 1;
}
}
