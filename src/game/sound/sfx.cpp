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
int CreateGroup2D(CSoundMgr*, const char* name, int maxChannels, int reclaimPolicy) asm("Audio__CreateSoundGroup2D");
int CreateGroup3D(CSoundMgr*, const char* name, int maxChannels, int reclaimPolicy) asm("Audio__CreateSoundGroup3D");
int DestroyGroup(CSoundMgr*, const char* name) asm("Audio__DestroySoundGroup");
Sfx2DPlayer* Audio__CreateSfx2DPlayer(CSoundMgr*, const char* name, const char* group) asm("Audio__CreateSfx2DPlayer");
Sfx3DPlayer* CreateSfx3DPlayer(CSoundMgr*, const char* name, const char* group) asm("Audio__CreateSfx3DPlayer");
SfxEnvPlayer* Audio__CreateSfxEnvPlayer(CSoundMgr*, const char* name, const char* group) asm("Audio__CreateSfxEnvPlayer");
int Audio__DestroySfxPlayer(CSoundMgr*, SfxPlayer*, int) asm("Audio__DestroySfxPlayer");
Sound3DParams* GetParams(Sfx3DPlayer*) asm("Sfx3DPlayer__GetParams");
void SetOcclusion(Sound3DParams*, SoundOcclusion*) asm("Sound3DParams__SetOcclusion");
void SetSurface(SoundOcclusion*, int surface, const SurfaceOcclusion*) asm("SoundOcclusion__SetSurface");
int SetVoiceVolume(SfxPlayer*, VoiceHandle*, float volume) asm("SfxPlayer__SetVoiceVolume");
int SetVoicePitch(SfxPlayer*, VoiceHandle*, float pitch) asm("SfxPlayer__SetVoicePitch");
int SetVoicePosSource(Sfx3DPlayer*, VoiceHandle*, const Vec3f* pos) asm("Sfx3DPlayer__SetVoicePositionSource");
int SetVoiceVelSource(Sfx3DPlayer*, VoiceHandle*, const Vec3f* vel) asm("Sfx3DPlayer__SetVoiceVelocitySource");
int SetVoicePosition(Sfx3DPlayer*, VoiceHandle*, const Vec3f* pos) asm("Sfx3DPlayer__SetVoicePosition");
int HasVoice(SfxPlayer*, VoiceHandle*) asm("SfxPlayer__HasVoice");
int SfxPlayer__SetVoiceVolumeAndPitch(SfxPlayer*, VoiceHandle*, float volume, float pitch) asm("SfxPlayer__SetVoiceVolumeAndPitch");
int SfxPlayer__StopVoice(SfxPlayer*, GP(VoiceHandle)*) asm("SfxPlayer__StopVoice");
Voice* GetVoice(VoiceHandle*) asm("VoiceHandle__GetVoice");
SfxPlayer* GetPlayer(Voice*) asm("Voice__GetPlayer");

extern "C" {
void Sfx__SetOcclusionEnabled(int on);
void Sfx__ApplyOcclusion(Sfx3DPlayer* player);
int Sfx__Play2D(const char* name, float volume, GP(VoiceHandle)* handle, float pitch);
int Sound__Play3D(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle);
int Sound__Play3DWithVolumePitch(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle, float volume, float pitch);
int Sound__Play3DWithSourceAndVolumePitch(const char* name, const Vec3f* pos, float volume, float pitch, GP(VoiceHandle)* handle);
SfxPlayer* Sound__GetHandleVoice(VoiceHandle* handle);
const char* Sfx__Get2DGroupName();
const char* Sfx__Get3DGroupName();
const char* Sfx__GetEnvGroupName();
void Sound__ClearHandle(GP(VoiceHandle)* handle);
void Sound__StoreHandle(GP(VoiceHandle)* to, VoiceHandle* handle);

// Loads the bank of the 2D sounds and makes their player.
int Sfx__Init2D(const char* bank, int maxChannels)
{
    lbl_8040568C = Audio__LoadBank(gSound, bank);
    CreateGroup2D(gSound, Sfx__Get2DGroupName(), maxChannels, kReclaimFirst);
    gSfx2DGroup = Audio__CreateSfx2DPlayer(gSound, "Sfx2D", Sfx__Get2DGroupName());
    return gSfx2DGroup != 0;
}

// Loads the bank of the level and makes the players of the 3D sounds and of the environment sounds. The background sounds of the
// environment go through the 2D player.
int Sfx__Init3D(const char* bank, int maxChannels3D, int maxChannelsEnv)
{
    lbl_80405688 = Audio__LoadBank(gSound, bank);
    CreateGroup3D(gSound, Sfx__Get3DGroupName(), maxChannels3D, kReclaimQuietest);
    CreateGroup3D(gSound, Sfx__GetEnvGroupName(), maxChannelsEnv, kReclaimQuietest);
    gSfx3DGroup = CreateSfx3DPlayer(gSound, "Sfx3D", Sfx__Get3DGroupName());
    gSfxEnvGroup = Audio__CreateSfxEnvPlayer(gSound, "SfxEnv", Sfx__GetEnvGroupName());
    if (gSfxEnvGroup) SfxEnvPlayer__SetAmbientPlayer(gSfxEnvGroup, gSfx2DGroup);
    Sfx__SetOcclusionEnabled(lbl_8040569C);
    return lbl_80405688 && gSfx3DGroup && gSfxEnvGroup;
}

// Undoes Sfx__Init3D.
void Sfx__Shutdown3D()
{
    Audio__DestroySfxPlayer(gSound, gSfxEnvGroup, 0);
    gSfxEnvGroup = 0;
    Audio__DestroySfxPlayer(gSound, gSfx3DGroup, 0);
    gSfx3DGroup = 0;
    DestroyGroup(gSound, Sfx__Get3DGroupName());
    DestroyGroup(gSound, Sfx__GetEnvGroupName());
    Audio__UnloadBank(gSound, lbl_80405688);
    lbl_80405688 = 0;
}

// Switches the occlusion of sounds by the level geometry on or off.
void Sfx__SetOcclusionEnabled(int on)
{
    lbl_8040569C = on;
    Sfx__ApplyOcclusion(gSfx3DGroup);
    Sfx__ApplyOcclusion(gSfxEnvGroup);
}

// Sets how much of a sound's volume and pitch passes through a surface of this type.
void Sfx__SetSurfaceOcclusion(int surface, float volume, float pitch)
{
    SurfaceOcclusion effect;
    effect.volume = volume;
    effect.pitch = pitch;
    SetSurface(&lbl_803D4A50, surface, &effect);
}

// Gives the player the occlusion test, or takes it away, as lbl_8040569C says.
void Sfx__ApplyOcclusion(Sfx3DPlayer* player)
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
            if (sound) SfxEnvPlayer__AddEmitter(gSfxEnvGroup, sound);
        }
    }
    table = (DatabaseTable*)dblFindSection(kChunkEnvZones, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            void* zone = dblGetItem(table, i);
            if (zone) SfxEnvPlayer__AddZone(gSfxEnvGroup, zone);
        }
    }
    return 1;
}

// Builds the search trees of the environment player, after its sounds and zones have been added.
int Sound__BuildEnvSoundTrees()
{
    if (gSfxEnvGroup) {
        SfxEnvPlayer__BuildEmitterGrid(gSfxEnvGroup);
        SfxEnvPlayer__BuildTriggerTree(gSfxEnvGroup);
    }
    return 1;
}

// In all the calls that start a sound, `handle` may be 0: then the sound cannot be changed or stopped later.
// The pitch is in semitones. They return 0 if there is no such sound.
void Sfx__Play2DDefault(const char* name, GP(VoiceHandle)* handle)
{
    Sfx__Play2D(name, 1.0f, handle, 0.0f);
}

int Sfx__Play2D(const char* name, float volume, GP(VoiceHandle)* handle, float pitch)
{
    Sound__ClearHandle(handle);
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
int Sound__Play3D(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle)
{
    return Sound__Play3DWithVolumePitch(name, pos, vel, handle, 1.0f, 0.0f);
}

int Sound__Play3DWithVolumePitch(const char* name, const Vec3f* pos, const Vec3f* vel, GP(VoiceHandle)* handle, float volume, float pitch)
{
    Sound__ClearHandle(handle);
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
int Sfx__Play3DDefault(const char* name, CActor* actor, GP(VoiceHandle)* handle)
{
    return Sound__Play3D(name, &actor->pos, &actor->vel, handle);
}

int Sfx__Play3D(const char* name, CActor* actor, float volume, float pitch, GP(VoiceHandle)* handle)
{
    return Sound__Play3DWithVolumePitch(name, &actor->pos, &actor->vel, handle, volume, pitch);
}

// Plays a sound at a fixed place.
int Sfx__Play3DAtPos(const char* name, const Vec3f* pos, GP(VoiceHandle)* handle)
{
    return Sound__Play3DWithSourceAndVolumePitch(name, pos, 1.0f, 0.0f, handle);
}

// Despite its name the sound does not follow *pos: the position is copied.
int Sound__Play3DWithSourceAndVolumePitch(const char* name, const Vec3f* pos, float volume, float pitch, GP(VoiceHandle)* handle)
{
    Sound__ClearHandle(handle);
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
int Sound__IsHandlePlaying(VoiceHandle* handle)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    return HasVoice(player, handle);
}

// Sets the volume of a sound, 0 to 1. Returns 0 if the sound has ended.
int Sound__SetHandleVolume(VoiceHandle* handle, float volume)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SetVoiceVolume(player, handle, volume);
    return 1;
}

// Sets the pitch of a sound, in semitones. Returns 0 if the sound has ended.
int Sound__SetHandlePitch(VoiceHandle* handle, float pitch)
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
void SfxLoop__Stop(GP(VoiceHandle)* handle)
{
    if (*handle) {
        SfxPlayer* player = Sound__GetHandleVoice(*handle);
        if (player) SfxPlayer__StopVoice(player, handle);
        else delete *handle;
        *handle = 0;
    }
}

// Releases the handle; the sound plays on.
void Sound__ReleaseHandle(GP(VoiceHandle)* handle)
{
    delete *handle;
    *handle = 0;
}

SfxEnvPlayer* Sound__GetEnvPlayer() { return gSfxEnvGroup; }

// The player (not the voice) that the sound of the handle belongs to, 0 if the sound has ended.
SfxPlayer* Sound__GetHandleVoice(VoiceHandle* handle)
{
    if (!handle) return 0;
    Voice* voice = GetVoice(handle);
    if (!voice) return 0;
    return GetPlayer(voice);
}

const char* Sfx__Get2DGroupName() { return "Sfx2DGroup"; }
const char* Sfx__Get3DGroupName() { return "Sfx3DGroup"; }
const char* Sfx__GetEnvGroupName() { return "SfxEnvGroup"; }

void Sound__ClearHandle(GP(VoiceHandle)* handle)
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
