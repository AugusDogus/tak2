// SplashSpawner: the splashes of what falls into the water, a model with an animated texture and particles for each.
#define OWNS_80086B0C
#include "game/functions.h"
#include "game/files.h"
#include "game/level.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/texture.h"
#include "game/world.h"

// Kinds of splashes, index of the tables below.
enum {
    kSplashBig = 0,
    kSplashTak = 1,
    kSplashSmall = 2,
    kSplashLog = 3              // only particles
};

// CWorld::splashes. It has no state.
struct SplashSpawner {
    char unused;

    SplashSpawner();
    ~SplashSpawner();
};

extern "C" {
extern GP(const char) lbl_803A0218[4];  // model and animation
extern GP(const char) lbl_803A0228[4];  // model in the dirty water of LEVEL_ST1D3
extern GP(const char) lbl_803A0238[4];  // particle effect
extern Vec3f lbl_803C5EAC[4];           // scale of the model

CSimple* CreateActorByTypeName(const char* name);
int ActorTypeIdFromName(const char* name);
Flags ActorTypeCategoryFromName(const char* name);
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
    const char* model = gWorld->setup->level == LEVEL_ST1D3 ? (const char*)lbl_803A0228[kind] : (const char*)lbl_803A0218[kind];
    if (model != 0 && model[0] != 0) {
        char path[104];
        sprintf(path, "Replace\\%s.dbl", model);
        if (dblFind(path) == 0) return 0;
        CSimple* actor = CreateActorByTypeName("Splash");
        if (actor == 0) return 0;
        Mtx33 rot;
        rot.SetIdentity();
        CActor__Place((char*)actor, pos, &rot);
        CSimple__SetName((char*)actor, model);
        actor->Simple_v45();
        actor->actorType = ActorTypeIdFromName("Splash");
        Flags category = ActorTypeCategoryFromName("Splash");
        actor->category |= category;
        CProtagonist__DisableCollision(actor);
        actor->ts->flags |= 0x400;
        actor->ts->flags |= 0x2000;
        actor->ts->state |= kInstanceNoZWrite;
        Vec3f scale = lbl_803C5EAC[kind];
        CSimple__SetScale(actor, &scale);
        ts_Actor* ts = actor->ts;
        if (ts->textureAnim == 0) ts->textureAnim = (TextureAnim*)TextureAnim__CreateForSet(GetFirstTextureSet());
        TextureAnim* anim = actor->ts->textureAnim;
        anim->uSpeed = 0.5f;
        TextureAnim__RefreshUvFlag((char*)anim);
        char motion[100];
        sprintf(motion, "%s.mdb", (const char*)lbl_803A0218[kind]);
        CActor__LoadMotionFrom(actor, "Environ\\WaterEffects", motion, 0, 0, 0, 0xFFFF);
        CActor__StartAnimationById((char*)actor, 0, 0x20, 1, 0, 0);
        CSimple__SetAlpha(actor, 0.0f);
        CSimple__AlphaToTarget(actor, 1.0f, 0.1f, 0);
        actor->fadeOutTime = 0.1f;
        CSimple__SetFadeOutBeforeRemoval((char*)actor, 1);
        CActor__MarkForDeath(actor, 0.5f);
    }
    ParticleEffect__Spawn(lbl_803A0238[kind], pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    return 1;
}
}
