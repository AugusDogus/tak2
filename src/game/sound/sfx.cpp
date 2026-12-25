// The sound effects of the game: the 2D, 3D and environment players, and the calls that start, change and stop a sound.
#include "game/functions.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/sound.h"

// Chunks of the level database with the sounds of the environment.
enum {
    kChunkEnvSounds = 0x600,    // table of EnvSoundDef
    kChunkEnvZones = 0x601      // table of EnvZoneDef
};

extern "C" {
// Loads the bank of the 2D sounds and makes their player.
int Sfx__Init2D(const char* bank, int maxChannels)
{
    lbl_8040568C = Audio__LoadBank(gSound, bank);
    Audio__CreateSoundGroup2D(gSound, Sfx__Get2DGroupName(), maxChannels, kReclaimFirst);
    gSfx2DGroup = Audio__CreateSfx2DPlayer(gSound, "Sfx2D", Sfx__Get2DGroupName());
    return gSfx2DGroup != 0;
}

// Loads the bank of the level and makes the players of the 3D sounds and of the environment sounds. The background sounds of the
// environment go through the 2D player.
int Sfx__Init3D(const char* bank, int maxChannels3D, int maxChannelsEnv)
{
    lbl_80405688 = Audio__LoadBank(gSound, bank);
    Audio__CreateSoundGroup3D(gSound, Sfx__Get3DGroupName(), maxChannels3D, kReclaimQuietest);
    Audio__CreateSoundGroup3D(gSound, Sfx__GetEnvGroupName(), maxChannelsEnv, kReclaimQuietest);
    gSfx3DGroup = Audio__CreateSfx3DPlayer(gSound, "Sfx3D", Sfx__Get3DGroupName());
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
    Audio__DestroySoundGroup(gSound, Sfx__Get3DGroupName());
    Audio__DestroySoundGroup(gSound, Sfx__GetEnvGroupName());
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
    SoundOcclusion__SetSurface(&lbl_803D4A50, surface, &effect);
}

// Gives the player the occlusion test, or takes it away, as lbl_8040569C says.
void Sfx__ApplyOcclusion(Sfx3DPlayer* player)
{
    if (player) {
        if (lbl_8040569C) Sound3DParams__SetOcclusion(Sfx3DPlayer__GetParams(player), &lbl_803D4A50);
        else Sound3DParams__SetOcclusion(Sfx3DPlayer__GetParams(player), 0);
    }
}

// Adds the sounds and the zones of the level database to the environment player.
int Sound__RegisterEnvSoundTables(DatabaseFile* database)
{
    if (!gSfxEnvGroup) return 0;
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkEnvSounds, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            EnvSoundDef* sound = (EnvSoundDef*)dblGetItem(table, i);
            if (sound) SfxEnvPlayer__AddEmitter(gSfxEnvGroup, sound);
        }
    }
    table = (DatabaseTable*)dblFindSection(kChunkEnvZones, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            EnvZoneDef* zone = (EnvZoneDef*)dblGetItem(table, i);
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
void Sfx__Play2DDefault(const char* name, S32* handle)
{
    Sfx__Play2D(name, 1.0f, handle, 0.0f);
}

int Sfx__Play2D(const char* name, float volume, S32* handle, float pitch)
{
    Sound__ClearHandle(handle);
    if (gSfx2DGroup && name && name[0]) {
        VoiceHandle* voice = gSfx2DGroup->CreateVoiceForSound(name);
        if (voice) {
            SfxPlayer__SetVoiceVolume(gSfx2DGroup, voice, volume);
            SfxPlayer__SetVoicePitch(gSfx2DGroup, voice, pitch);
            SfxPlayer__StartVoice(gSfx2DGroup, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Plays a sound that follows *pos and *vel, which must live as long as it does.
int Sound__Play3D(const char* name, const Vec3f* pos, const Vec3f* vel, S32* handle)
{
    return Sound__Play3DWithVolumePitch(name, pos, vel, handle, 1.0f, 0.0f);
}

int Sound__Play3DWithVolumePitch(const char* name, const Vec3f* pos, const Vec3f* vel, S32* handle, float volume, float pitch)
{
    Sound__ClearHandle(handle);
    if (gSfx3DGroup && name && name[0]) {
        VoiceHandle* voice = gSfx3DGroup->CreateVoiceForSound(name);
        if (voice) {
            SfxPlayer__SetVoiceVolume(gSfx3DGroup, voice, volume);
            SfxPlayer__SetVoicePitch(gSfx3DGroup, voice, pitch);
            Sfx3DPlayer__SetVoicePositionSource(gSfx3DGroup, voice, pos);
            Sfx3DPlayer__SetVoiceVelocitySource(gSfx3DGroup, voice, vel);
            SfxPlayer__StartVoice(gSfx3DGroup, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Plays a sound that follows an actor.
int Sfx__Play3DDefault(const char* name, CActor* actor, S32* handle)
{
    return Sound__Play3D(name, &actor->pos, &actor->vel, handle);
}

int Sfx__Play3D(const char* name, CActor* actor, float volume, float pitch, S32* handle)
{
    return Sound__Play3DWithVolumePitch(name, &actor->pos, &actor->vel, handle, volume, pitch);
}

// Plays a sound at a fixed place.
int Sfx__Play3DAtPos(const char* name, const Vec3f* pos, S32* handle)
{
    return Sound__Play3DWithSourceAndVolumePitch(name, pos, 1.0f, 0.0f, handle);
}

// Despite its name the sound does not follow *pos: the position is copied.
int Sound__Play3DWithSourceAndVolumePitch(const char* name, const Vec3f* pos, float volume, float pitch, S32* handle)
{
    Sound__ClearHandle(handle);
    if (gSfx3DGroup && name && name[0]) {
        VoiceHandle* voice = gSfx3DGroup->CreateVoiceForSound(name);
        if (voice) {
            SfxPlayer__SetVoiceVolume(gSfx3DGroup, voice, volume);
            SfxPlayer__SetVoicePitch(gSfx3DGroup, voice, pitch);
            Sfx3DPlayer__SetVoicePosition(gSfx3DGroup, voice, pos);
            SfxPlayer__StartVoice(gSfx3DGroup, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Does the handle still have a voice?
int Sound__IsHandlePlaying(S32 handle)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    return SfxPlayer__HasVoice(player, (VoiceHandle*)handle);
}

// Sets the volume of a sound, 0 to 1. Returns 0 if the sound has ended.
int Sound__SetHandleVolume(S32 handle, float volume)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SfxPlayer__SetVoiceVolume(player, (VoiceHandle*)handle, volume);
    return 1;
}

// Sets the pitch of a sound, in semitones. Returns 0 if the sound has ended.
int Sound__SetHandlePitch(S32 handle, float pitch)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SfxPlayer__SetVoicePitch(player, (VoiceHandle*)handle, pitch);
    return 1;
}

// Despite its name: sets how much of a sound goes to the reverb and directly to the output, each 0 to 1.
int Sound__SetHandleVolumeAndPitch(S32 handle, float reverb, float dry)
{
    SfxPlayer* player = Sound__GetHandleVoice(handle);
    if (!player) return 0;
    SfxPlayer__SetVoiceVolumeAndPitch(player, (VoiceHandle*)handle, reverb, dry);
    return 1;
}

// Stops the sound and releases the handle.
void SfxLoop__Stop(S32* handle)
{
    if (*handle) {
        SfxPlayer* player = Sound__GetHandleVoice(*handle);
        if (player) SfxPlayer__StopVoice(player, (VoiceHandle**)handle);
        else delete (VoiceHandle*)*handle;
        *handle = 0;
    }
}

// Releases the handle; the sound plays on.
void Sound__ReleaseHandle(S32* handle)
{
    delete (VoiceHandle*)*handle;
    *handle = 0;
}

SfxEnvPlayer* Sound__GetEnvPlayer() { return gSfxEnvGroup; }

// The player (not the voice) that the sound of the handle belongs to, 0 if the sound has ended.
SfxPlayer* Sound__GetHandleVoice(S32 handle)
{
    if (!handle) return 0;
    Voice* voice = VoiceHandle__GetVoice((VoiceHandle*)handle);
    if (!voice) return 0;
    return Voice__GetPlayer(voice);
}

const char* Sfx__Get2DGroupName() { return "Sfx2DGroup"; }
const char* Sfx__Get3DGroupName() { return "Sfx3DGroup"; }
const char* Sfx__GetEnvGroupName() { return "SfxEnvGroup"; }

void Sound__ClearHandle(S32* handle)
{
    if (handle) *handle = 0;
}

// Gives the handle to the caller, or releases it if the caller does not want it.
void Sound__StoreHandle(S32* to, VoiceHandle* handle)
{
    if (to) *to = (S32)handle;
    else delete handle;
}
}
