// Health of the avatar, and the functions that its own animation scripts call (registered in CAvatar__Init).
#define OWNS_80115840
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/world.h"

extern "C" {
void CAvatar__SetHealth(CAvatar* self, float health);
void CAvatar__RumbleForDamage(CAvatar* self, float change);
void CAvatar__HideTether(CAvatar* self);
int CAvatar__StartAnimation(CAvatar* self, int animation, int restart, int advance, int thread, int remap);

void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
int IsInNapalm(NapalmManager* napalm, Vec3f pos) asm("NapalmManager__IsInPuddle");
int Say(AvatarVoice* voice, const char* line, int priority, float volume) asm("AvatarVoice__Say");
}

// CAvatar::healthState
enum {
    HEALTH_FULL = 0,
    HEALTH_GOOD = 1,                    // above 0.2
    HEALTH_LOW = 2,
    HEALTH_DEAD = 3
};

static inline int Level() { return gWorld->setup->level; }
static inline int IsNoDamageLevel() { return gLevels[Level()].flags & LEVEL_NO_DAMAGE; }
static inline int IsCutsceneShown(const CGameMgr* game)
{
    int shown = 1;
    if (!game->cutscenePlayer->bottomBar) shown = 0;
    return shown;
}

extern "C" {
// Sends the event whose number the script gives.
void AvatarTriggerEvent(CAvatar* self, int thread)
{
    SendEvent(&gEvents, ts_PopInt(self->ts, thread), 0, 0, 0);
}

// Changes the health. A loss does nothing while the avatar is invulnerable or a cutscene is shown; otherwise the feather
// shows an effect and the avatar also loses juju, 100 times the loss. Then the display of the health comes up, but not in levels
// for two players, in the phoenix fight and in the arena mini game.
void CAvatar__AdjustHealth(CAvatar* self, float change)
{
    if (change < 0.0f && !IsNoDamageLevel()) {
        if (self->invulnerableTime != 0.0f || IsCutsceneShown(gGame)) return;
        void* bone = CActor__GetBoneById(self, self->featherBone);
        if (bone) Attacher__AttachEmitterToBone("Health", self, (Bone*)bone, 1.0f, 0.0f);
        AvatarInventory__PayJuju(self->inventory, 1, -change * 100.0f);
    }
    CAvatar__RumbleForDamage(self, change);
    if (!IsNoDamageLevel()) CAvatar__SetHealth(self, self->health + change);
    if (gGame->IsTwoPlayerLevel(Level())) return;
    if (Level() == LEVEL_D_PHNX || Level() == LEVEL_D_ARENA) return;
    if (IsNoDamageLevel()) return;
    gWorld->hud->ShowHealth(0);
}

// Sets the health, at most maxHealth. While the avatar is invulnerable it can only rise, while it carries a sheep it stays
// at 0.05 or more, and less than 0.01 is nothing. Without health the avatar dies, once.
void CAvatar__SetHealth(CAvatar* self, float health)
{
    if (self->invulnerableTime != 0.0f && health < self->health) return;
    self->health = health;
    if (self->health > self->maxHealth) self->health = self->maxHealth;
    if (self->mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId(self->modes[AVATAR_MODE_ROAM]) == 1) self->health = Max(0.05f, self->health);
    if (self->health < 0.01f) self->health = 0.0f;
    if (self->health >= 1.0f) {
        self->healthState = HEALTH_FULL;
    } else if (self->health > 0.2f) {
        self->healthState = HEALTH_GOOD;
    } else if (self->health > 0.0f) {
        self->healthState = HEALTH_LOW;
    } else if (self->healthState != HEALTH_DEAD) {
        bool onCatapult = false;
        if (self->mode == AVATAR_MODE_MOUNT && AvatarModeMount__IsCatapult((AvatarModeMount*)(AvatarMode*)self->modes[AVATAR_MODE_MOUNT])) onCatapult = true;
        CAvatar__EnableControl(self, 0);
        if (onCatapult) {
            SendEvent(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_AVATAR_DIED, 0, self, 0);
            CAvatar__StartAnimation(self, 0, 1, 1, 0, 1);
        } else if (self->mode == AVATAR_MODE_UPDRAFT && AvatarModeUpdraft__GetStateId(&self->updraftMode) == 3) {
            CAvatar__StartAnimation(self, 0x7600, 1, 1, 0, 1);
            SendEvent(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_AVATAR_DIED, 0, self, 0);
        } else {
            CAvatar__StartAnimation(self, 0, 1, 1, 0, 1);
            SendEvent(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_AVATAR_DIED, 0, self, 0);
        }
        self->healthState = HEALTH_DEAD;
        CAvatar__HideTether(self);
    }
}

// Rumble of the controller for a loss of health: the greater the loss, the stronger. None while the game is paused.
void CAvatar__RumbleForDamage(CAvatar* self, float change)
{
    int strength = 0;
    int ms = 1000;
    if (change < -0.5f) {
        strength = 456;
    } else if (change < -0.2f) {
        strength = 406;
    } else if (change < -0.02f) {
        strength = 336;
    } else if (change < 0.0f) {
        strength = 336;
        ms = 10;
    }
    if (gTime.mode != Clock::kPaused && ((ControllerMap*)CAvatar__GetControllerMap((char*)self))->device)
        ((ControllerMap*)CAvatar__GetControllerMap((char*)self))->device->StartRumbleFor(ms, strength, 0);
}

// Plays a sound at the avatar: name, volume, and whether to keep its handle for AvatarStopLoopSfx.
void TempAvatarPlaySfx(CAvatar* self, int thread)
{
    int owned = 1;
    char* name = ts_PopString(self->ts, thread, &owned);
    float volume = ts_PopFloat(self->ts, thread);
    int keep = ts_PopInt(self->ts, thread);
    SfxLoop__Stop(&self->scriptSound);
    if (Sfx__Play3D(name, self, volume, 0.0f, (int*)&self->scriptSound) && !keep) {
        if (self->scriptSound) VoiceHandle__Destroy((VoiceHandle*)self->scriptSound, 3);
        self->scriptSound = keep;
    }
    owned = 0;
}

// Says a line in the voice of the character that is played: its name with the prefix of the character, or without it if there is no
// such line. For a character without a prefix the plain name is tried first. The result is always 1.
int CAvatar__Say(CAvatar* self, char* line, float volume)
{
    int said = 0;
    char name[64];                      // not set for a character without a prefix, but used all the same
    switch (gGame->characters[self->playerIndex]) {
    case 4: sprintf(name, "jib_%s", line); break;
    case 2: sprintf(name, "jbv_%s", line); break;
    case 8: sprintf(name, "TLA_%s", line); break;
    case 5: sprintf(name, "flo_%s", line); break;
    case 6: sprintf(name, "fau_%s", line); break;
    case 7: sprintf(name, "dju_%s", line); break;
    case 3: sprintf(name, "loc_%s", line); break;
    default: said = Say(&self->voice, line, 1, volume); break;
    }
    if (said == 0) {
        if (Say(&self->voice, name, 1, volume) == 0) Say(&self->voice, line, 1, volume);
    }
    return 1;
}

// Says a line: name, volume.
void AvatarSay(CAvatar* self, int thread)
{
    int owned = 1;
    char* line = ts_PopString(self->ts, thread, &owned);
    CAvatar__Say(self, line, ts_PopFloat(self->ts, thread));
    owned = 0;
}

// The result is 0 with every camera: fn_800FE9A8 does nothing but return 0.
void AvatarCheckCamNoY(CAvatar* self, int thread)
{
    int result;
    if (gCameraMgr->stack.cur->Camera_v04() == kFollowCam)
        result = fn_800FE9A8((FollowCamera*)CameraList__Find(&gCameraMgr->stack, kFollowCam));
    else
        result = 0;
    ts_PushInt(self->ts, thread, result);
}

// Shows a particle effect: name, and 1 for a place under the rattle, otherwise it is at the feet.
void AvatarShowParticleEffect(CAvatar* self, int thread)
{
    int owned = 1;
    char* name = ts_PopString(self->ts, thread, &owned);
    Vec3f pos;
    switch (ts_PopInt(self->ts, thread)) {
    case 0:
    default:
        pos = self->pos;
        break;
    case 1: {
        U8 bone;
        CActor__GetBoneMatrix(self, "rattle", &bone);
        pos = CActor__GetBonePos(self, bone);
        SetY(pos, self->pos.y);
        break;
    }
    }
    ParticleEffect__Spawn(name, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    owned = 0;
}

void AvatarStopLoopSfx(CAvatar* self, int thread) { SfxLoop__Stop(&self->scriptSound); }

void AvatarAdjustHealth(CAvatar* self, int thread) { CAvatar__AdjustHealth(self, ts_PopFloat(self->ts, thread)); }
}

static inline int Surface(CAvatar* self) { return ((AvatarModeRoam*)self->CurrentMode())->surface; }

extern "C" {
// Tests whether the avatar stands on a surface: 0 hot, 1 ice, 2 mud. The hot surface does not count in napalm of kind 1,
// and off it the effects at the feet end. In Gyre Mountain and in the Wanderlands every number asks for ice or hot ground.
void AvatarOnSurface(CAvatar* self, int thread)
{
    self->ts->threads[thread]->condition = 0;
    int surface = ts_PopInt(self->ts, thread);
    if (Level() == LEVEL_ST2RAA || Level() == LEVEL_ANMLPZZL) {
        S32 onGround;
        self->isOnGround->Get(&onGround);
        if (onGround) {
            if (Surface(self) == (int)gWorld->surfaceIceSlide || Surface(self) == (int)gWorld->surfaceHot)
                self->ts->threads[thread]->condition = 1;
        }
        return;
    }
    switch (surface) {
    case 0:
        if (Surface(self) == (int)gWorld->surfaceHot) {
            if (!gWorld->napalm || IsInNapalm(gWorld->napalm, self->pos) != 1) self->ts->threads[thread]->condition = 1;
        }
        if (!self->ts->threads[thread]->condition) {
            if (self->hotFootEffects[0]) Attacher__SetEnabled((U32)self->hotFootEffects[0], 0);
            if (self->hotFootEffects[1]) Attacher__SetEnabled((U32)self->hotFootEffects[1], 0);
        }
        break;
    case 1:
        if (Surface(self) == (int)gWorld->surfaceIceSlide) self->ts->threads[thread]->condition = 1;
        break;
    case 2:
        if (Surface(self) == (int)gWorld->surfaceMud) self->ts->threads[thread]->condition = 1;
        break;
    }
}

void DebugSignal(CAvatar* self, int thread) {}
}
