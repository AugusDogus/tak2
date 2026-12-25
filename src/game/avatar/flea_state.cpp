// The state in which the avatar carries the flea: constructor and destructor.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/files.h"
#include "game/level.h"
#include "game/script.h"
#include "game/world.h"
#include "game/inline/helpers.h"

extern "C" {
extern Vec3f kZeroVector;                  // zero
CActor* CreateActor_FleaState(const char* type, const char* model, const char*, const char* script, const Vec3f& pos, int visibilitySet,
    float yaw) asm("Simple__CreateFromType");
}

#ifndef WHOLE_UNIT
extern template struct FunctorA<AvatarRoamFlea>;
extern template struct FunctorB<AvatarRoamFlea>;
#endif

static inline void GetPath(LoadContext& files, char* path) { strcpy(path, files.path); }

// Creates the flea in the levels that have one (hasFlea). In Flea Flyer its AI script is told that this is the minigame.
AvatarRoamFlea::AvatarRoamFlea(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamFlea::On_80163C28),
      on_120(this, &AvatarRoamFlea::On_80163DAC),
      on_130(this, &AvatarRoamFlea::On_80163EFC),
      on_140(this, &AvatarRoamFlea::On_80163F9C)
{
    AvatarInputMap* map = &inputs;
    map->handlers[AVATAR_INPUT_Z][AVATAR_INPUT_PRESSED] = &on_110;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &on_120;
    map->stick = &on_140;
    switch (Level()) {
    case LEVEL_ST1D1:
    case LEVEL_ST1D2:
    case LEVEL_ST1D3:
    case LEVEL_PLNTRM1A:
    case LEVEL_PLNTRM1B:
    case LEVEL_ANMLTMPL:
    case LEVEL_ST2RAA:
    case LEVEL_ST2RAB:
    case LEVEL_ANMLPZZL:
    case LEVEL_DRMFORT:
    case LEVEL_D_FLEA:
    case LEVEL_HOLONED:
        hasFlea = 1;
        break;
    default:
        hasFlea = 0;
        break;
    }
    flea = 0;
    if (hasFlea) {
        // Its files are named from the root directory.
        char directory[0x100];
        GetPath(gDataPath, directory);
        LoadContext__SetBasePath(&gDataPath, "");
        flea = CreateActor_FleaState("flea", "jibolbaflea", "", "environ\\flea\\flea.adb", kZeroVector, -1, 0.0f);
        LoadContext__SetBasePath(&gDataPath, directory);
        if (flea) {
            CSimple__RunAIScript((CSimple*)flea);
            flea->excludeMask = kLayer00200000;
            flea->category |= kLayer00001000;
            bone = CActor__GetBoneIdByName(flea, "pelvis");
            if (Level() == LEVEL_D_FLEA) {
                U8 flags = flea->ts->threads[TS_THREAD_AI]->flags;
                flea->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
                ts_SetVarInt(flea->ts, TS_THREAD_AI, "bIsDinkyFleaGame", 1);
                flea->ts->threads[TS_THREAD_AI]->flags = flags;
            }
        }
    }
}

AvatarRoamFlea::~AvatarRoamFlea()
{
    delete flea;
    flea = 0;
}
