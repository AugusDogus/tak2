// The sound effects of the game: the 2D, 3D and environment players, and the calls that start, change and stop a sound.
#define OWNS_801C0580
#include "game/functions.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/sound.h"

// Chunks of the level database with the sounds of the environment.
enum {
    kChunkEnvSounds = 0x600,    // table of EnvSoundDef
    kChunkEnvZones = 0x601      // table of EnvZoneDef
};

// The library functions with their real types.
SoundBank* Audio__LoadBank(CSoundMgr*, const char* name) asm("Audio__LoadBank");
int Audio__UnloadBank(CSoundMgr*, SoundBank*) asm("Audio__UnloadBank");
int CreateGroup2D(CSoundMgr*, const char* name, int maxChannels, int reclaimPolicy) asm("fn_8025BE68");
int CreateGroup3D(CSoundMgr*, const char* name, int maxChannels, int reclaimPolicy) asm("fn_8025C378");
int DestroyGroup(CSoundMgr*, const char* name) asm("fn_8025CD2C");
Sfx2DPlayer* Audio__CreateSfx2DPlayer(CSoundMgr*, const char* name, const char* group) asm("Audio__CreateSfx2DPlayer");
Sfx3DPlayer* CreateSfx3DPlayer(CSoundMgr*, const char* name, const char* group) asm("fn_8025D1F4");
SfxEnvPlayer* Audio__CreateSfxEnvPlayer(CSoundMgr*, const char* name, const char* group) asm("Audio__CreateSfxEnvPlayer");
int Audio__DestroySfxPlayer(CSoundMgr*, SfxPlayer*, int) asm("Audio__DestroySfxPlayer");
Sound3DParams* GetParams(Sfx3DPlayer*) asm("fn_802640DC");
void SetOcclusion(Sound3DParams*, SoundOcclusion*) asm("fn_80263F68");
void SetSurface(SoundOcclusion*, int surface, const SurfaceOcclusion*) asm("fn_8026B0BC");
int SetVoiceVolume(SfxPlayer*, VoiceHandle*, float volume) asm("fn_802648D4");
int SetVoicePitch(SfxPlayer*, VoiceHandle*, float pitch) asm("fn_8026491C");
int SetVoicePosSource(Sfx3DPlayer*, VoiceHandle*, const Vec3f* pos) asm("fn_80264154");
int SetVoiceVelSource(Sfx3DPlayer*, VoiceHandle*, const Vec3f* vel) asm("fn_802641E4");
int SetVoicePosition(Sfx3DPlayer*, VoiceHandle*, const Vec3f* pos) asm("fn_8026410C");
int HasVoice(SfxPlayer*, VoiceHandle*) asm("fn_80264A50");
int SfxPlayer__SetVoiceVolumeAndPitch(SfxPlayer*, VoiceHandle*, float volume, float pitch) asm("SfxPlayer__SetVoiceVolumeAndPitch");
int SfxPlayer__StopVoice(SfxPlayer*, GP(VoiceHandle)*) asm("SfxPlayer__StopVoice");
Voice* GetVoice(VoiceHandle*) asm("fn_8026A61C");
SfxPlayer* GetPlayer(Voice*) asm("fn_80268480");

extern "C" {
void fn_801C0790(int on);
void fn_801C07F8(Sfx3DPlayer* player);
int Sfx_Play2D(const char* name, float volume, GP(VoiceHandle)* handle, float pitch);
int fn_801C0A78(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle);
int Sound__Play3DWithVolumePitch(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle, float volume, float pitch);
int Sound__Play3DWithSourceAndVolumePitch(const char* name, const Vec3f* pos, float volume, float pitch, GP(VoiceHandle)* handle);
SfxPlayer* Sound__GetHandleVoice(VoiceHandle* handle);
const char* fn_801C0F68();
const char* fn_801C0F74();
const char* fn_801C0F80();
void fn_801C0F8C(GP(VoiceHandle)* handle);
void Sound__StoreHandle(GP(VoiceHandle)* to, VoiceHandle* handle);

// Loads the bank of the 2D sounds and makes their player.
int Sfx_Init2D(const char* bank, int maxChannels)
{
    lbl_8040568C = Audio__LoadBank(gSound, bank);
    CreateGroup2D(gSound, fn_801C0F68(), maxChannels, kReclaimFirst);
    gSfx2DGroup = Audio__CreateSfx2DPlayer(gSound, "Sfx2D", fn_801C0F68());
    return gSfx2DGroup != 0;
}

// Loads the bank of the level and makes the players of the 3D sounds and of the environment sounds. The background sounds of the
// environment go through the 2D player.
int Sfx_Init3D(const char* bank, int maxChannels3D, int maxChannelsEnv)
{
    lbl_80405688 = Audio__LoadBank(gSound, bank);
    CreateGroup3D(gSound, fn_801C0F74(), maxChannels3D, kReclaimQuietest);
    CreateGroup3D(gSound, fn_801C0F80(), maxChannelsEnv, kReclaimQuietest);
    gSfx3DGroup = CreateSfx3DPlayer(gSound, "Sfx3D", fn_801C0F74());
    gSfxEnvGroup = Audio__CreateSfxEnvPlayer(gSound, "SfxEnv", fn_801C0F80());
    if (gSfxEnvGroup) fn_80266304(gSfxEnvGroup, gSfx2DGroup);
    fn_801C0790(lbl_8040569C);
    return lbl_80405688 && gSfx3DGroup && gSfxEnvGroup;
}

// Undoes Sfx_Init3D.
void fn_801C0708()
{
    Audio__DestroySfxPlayer(gSound, gSfxEnvGroup, 0);
    gSfxEnvGroup = 0;
    Audio__DestroySfxPlayer(gSound, gSfx3DGroup, 0);
    gSfx3DGroup = 0;
    DestroyGroup(gSound, fn_801C0F74());
    DestroyGroup(gSound, fn_801C0F80());
    Audio__UnloadBank(gSound, lbl_80405688);
    lbl_80405688 = 0;
}

// Switches the occlusion of sounds by the level geometry on or off.
void fn_801C0790(int on)
{
    lbl_8040569C = on;
    fn_801C07F8(gSfx3DGroup);
    fn_801C07F8(gSfxEnvGroup);
}

// Sets how much of a sound's volume and pitch passes through a surface of this type.
void fn_801C07C0(int surface, float volume, float pitch)
{
    SurfaceOcclusion effect;
    effect.volume = volume;
    effect.pitch = pitch;
    SetSurface(&lbl_803D4A50, surface, &effect);
}

// Gives the player the occlusion test, or takes it away, as lbl_8040569C says.
void fn_801C07F8(Sfx3DPlayer* player)
{
    if (player) {
        if (lbl_8040569C) SetOcclusion(GetParams(player), &lbl_803D4A50);
        else SetOcclusion(GetParams(player), 0);
    }
}

// Adds the sounds and the zones of the level database to the environment player.
int Sound__RegisterEnvSoundTables(DatabaseFile* database)
{
    if (!gSfxEnvGroup) return 0;
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkEnvSounds, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            void* sound = dblGetItem(table, i);
            if (sound) fn_8026648C(gSfxEnvGroup, sound);
        }
    }
    table = (DatabaseTable*)dblFindSection(kChunkEnvZones, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            void* zone = dblGetItem(table, i);
            if (zone) fn_802665C8(gSfxEnvGroup, zone);
        }
    }
    return 1;
}

// Builds the search trees of the environment player, after its sounds and zones have been added.
int fn_801C093C()
{
    if (gSfxEnvGroup) {
        fn_80266594(gSfxEnvGroup);
        SfxEnvPlayer__BuildTriggerTree(gSfxEnvGroup);
    }
    return 1;
}

// In all the calls that start a sound, `handle` may be 0: then the sound cannot be changed or stopped later.
// The pitch is in semitones. They return 0 if there is no such sound.
void fn_801C0974(const char* name, GP(VoiceHandle)* handle)
{
    Sfx_Play2D(name, 1.0f, handle, 0.0f);
}

int Sfx_Play2D(const char* name, float volume, GP(VoiceHandle)* handle, float pitch)
{
    fn_801C0F8C(handle);
    if (gSfx2DGroup && name && name[0]) {
        VoiceHandle* voice = gSfx2DGroup->CreateVoiceForSound(name);
        if (voice) {
            SetVoiceVolume(gSfx2DGroup, voice, volume);
            SetVoicePitch(gSfx2DGroup, voice, pitch);
            SfxPlayer__StartVoice(gSfx2DGroup, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Plays a sound that follows *pos and *vel, which must live as long as it does.
int fn_801C0A78(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle)
{
    return Sound__Play3DWithVolumePitch(name, pos, vel, handle, 1.0f, 0.0f);
}

int Sound__Play3DWithVolumePitch(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle, float volume, float pitch)
{
    fn_801C0F8C(handle);
    if (gSfx3DGroup && name && name[0]) {
        VoiceHandle* voice = gSfx3DGroup->CreateVoiceForSound(name);
        if (voice) {
            SetVoiceVolume(gSfx3DGroup, voice, volume);
            SetVoicePitch(gSfx3DGroup, voice, pitch);
            SetVoicePosSource(gSfx3DGroup, voice, pos);
            SetVoiceVelSource(gSfx3DGroup, voice, vel);
            SfxPlayer__StartVoice(gSfx3DGroup, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Plays a sound that follows an actor.
int fn_801C0BA4(const char* name, CActor* actor, GP(VoiceHandle)* handle)
{
    return fn_801C0A78(name, &actor->pos, &actor->vel, handle);
}

int Sfx_Play3D(const char* name, CActor* actor, float volume, float pitch, GP(VoiceHandle)* handle)
{
    return Sound__Play3DWithVolumePitch(name, &actor->pos, &actor->vel, handle, volume, pitch);
}

// Plays a sound at a fixed place.
int Sfx_Play3DAtPos(const char* name, const Vec3f* pos, GP(VoiceHandle)* handle)
{
    return Sound__Play3DWithSourceAndVolumePitch(name, pos, 1.0f, 0.0f, handle);
}

// Despite its name the sound does not follow *pos: the position is copied.
int Sound__Play3DWithSourceAndVolumePitch(const char* name, const Vec3f* pos, float volume, float pitch, GP(VoiceHandle)* handle)
{
    fn_801C0F8C(handle);
    if (gSfx3DGroup && name && name[0]) {
        VoiceHandle* voice = gSfx3DGroup->CreateVoiceForSound(name);
        if (voice) {
            SetVoiceVolume(gSfx3DGroup, voice, volume);
            SetVoicePitch(gSfx3DGroup, voice, pitch);
            SetVoicePosition(gSfx3DGroup, voice, pos);
            SfxPlayer__StartVoice(gSfx3DGroup, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Does the handle still have a voice?
int fn_801C0D14(VoiceHandle* handle)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    return HasVoice(player, handle);
}

// Sets the volume of a sound, 0 to 1. Returns 0 if the sound has ended.
int fn_801C0D58(VoiceHandle* handle, float volume)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SetVoiceVolume(player, handle, volume);
    return 1;
}

// Sets the pitch of a sound, in semitones. Returns 0 if the sound has ended.
int fn_801C0DB0(VoiceHandle* handle, float pitch)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SetVoicePitch(player, handle, pitch);
    return 1;
}

int Sound__SetHandleVolumeAndPitch(VoiceHandle* handle, float volume, float pitch)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SfxPlayer__SetVoiceVolumeAndPitch(player, handle, volume, pitch);
    return 1;
}

// Stops the sound and releases the handle.
void SfxLoop_Stop(GP(VoiceHandle)* handle)
{
    if (*handle) {
        SfxPlayer* player = Sound__GetHandleVoice(*handle);
        if (player) SfxPlayer__StopVoice(player, handle);
        else delete *handle;
        *handle = 0;
    }
}

// Releases the handle; the sound plays on.
void fn_801C0ED8(GP(VoiceHandle)* handle)
{
    delete *handle;
    *handle = 0;
}

SfxEnvPlayer* fn_801C0F1C() { return gSfxEnvGroup; }

// The player (not the voice) that the sound of the handle belongs to, 0 if the sound has ended.
SfxPlayer* Sound__GetHandleVoice(VoiceHandle* handle)
{
    if (!handle) return 0;
    Voice* voice = GetVoice(handle);
    if (!voice) return 0;
    return GetPlayer(voice);
}

const char* fn_801C0F68() { return "Sfx2DGroup"; }
const char* fn_801C0F74() { return "Sfx3DGroup"; }
const char* fn_801C0F80() { return "SfxEnvGroup"; }

void fn_801C0F8C(GP(VoiceHandle)* handle)
{
    if (handle) *handle = 0;
}

// Gives the handle to the caller, or releases it if the caller does not want it.
void Sound__StoreHandle(GP(VoiceHandle)* to, VoiceHandle* handle)
{
    if (to) *to = handle;
    else delete handle;
}
}
