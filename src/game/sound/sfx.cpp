// The sound effects of the game: the 2D, 3D and environment players, and the calls that start, change and stop a sound.
#include "game/functions.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/sound.h"

GP(SoundBank) gSfx3DBank = 0;
GP(SoundBank) gSfx2DBank = 0;
GP(Sfx2DPlayer) gSfx2DPlayer = 0;
GP(Sfx3DPlayer) gSfx3DPlayer = 0;
GP(SfxEnvPlayer) gSfxEnvPlayer = 0;
S32 gSoundOcclusionEnabled = 1;

extern "C" {
// Loads the bank of the 2D sounds and makes their player.
int Sfx__Init2D(const char* bank, int maxChannels)
{
    gSfx2DBank = Audio__LoadBank(gSound, bank);
    Audio__CreateSoundGroup2D(gSound, Sfx__Get2DGroupName(), maxChannels, kReclaimFirst);
    gSfx2DPlayer = Audio__CreateSfx2DPlayer(gSound, "Sfx2D", Sfx__Get2DGroupName());
    return gSfx2DPlayer != 0;
}

// Loads the bank of the level and makes the players of the 3D sounds and of the environment sounds. The background sounds of the
// environment go through the 2D player.
int Sfx__Init3D(const char* bank, int maxChannels3D, int maxChannelsEnv)
{
    gSfx3DBank = Audio__LoadBank(gSound, bank);
    Audio__CreateSoundGroup3D(gSound, Sfx__Get3DGroupName(), maxChannels3D, kReclaimQuietest);
    Audio__CreateSoundGroup3D(gSound, Sfx__GetEnvGroupName(), maxChannelsEnv, kReclaimQuietest);
    gSfx3DPlayer = Audio__CreateSfx3DPlayer(gSound, "Sfx3D", Sfx__Get3DGroupName());
    gSfxEnvPlayer = Audio__CreateSfxEnvPlayer(gSound, "SfxEnv", Sfx__GetEnvGroupName());
    if (gSfxEnvPlayer) SfxEnvPlayer__SetAmbientPlayer(gSfxEnvPlayer, gSfx2DPlayer);
    Sfx__SetOcclusionEnabled(gSoundOcclusionEnabled);
    return gSfx3DBank && gSfx3DPlayer && gSfxEnvPlayer;
}

// Undoes Sfx__Init3D.
void Sfx__Shutdown3D()
{
    Audio__DestroySfxPlayer(gSound, gSfxEnvPlayer, 0);
    gSfxEnvPlayer = 0;
    Audio__DestroySfxPlayer(gSound, gSfx3DPlayer, 0);
    gSfx3DPlayer = 0;
    Audio__DestroySoundGroup(gSound, Sfx__Get3DGroupName());
    Audio__DestroySoundGroup(gSound, Sfx__GetEnvGroupName());
    Audio__UnloadBank(gSound, gSfx3DBank);
    gSfx3DBank = 0;
}

// Switches the occlusion of sounds by the level geometry on or off.
void Sfx__SetOcclusionEnabled(int on)
{
    gSoundOcclusionEnabled = on;
    Sfx__ApplyOcclusion(gSfx3DPlayer);
    Sfx__ApplyOcclusion(gSfxEnvPlayer);
}

// Sets the factors of volume and doppler pitch for a sound behind a surface of this type.
void Sfx__SetSurfaceOcclusion(int surface, float volume, float pitch)
{
    SurfaceOcclusion effect;
    effect.volume = volume;
    effect.pitch = pitch;
    SoundOcclusion__SetSurface(&gSoundOcclusion, surface, &effect);
}

// Gives the player the occlusion test if occlusion is on, otherwise takes it away.
void Sfx__ApplyOcclusion(Sfx3DPlayer* player)
{
    if (player) {
        if (gSoundOcclusionEnabled) Sound3DParams__SetOcclusion(Sfx3DPlayer__GetParams(player), &gSoundOcclusion);
        else Sound3DParams__SetOcclusion(Sfx3DPlayer__GetParams(player), 0);
    }
}

// Adds the sounds and the zones of the level database to the environment player.
int Sound__RegisterEnvSoundTables(DatabaseFile* database)
{
    if (!gSfxEnvPlayer) return 0;
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkEnvSounds, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            EnvSoundDef* sound = (EnvSoundDef*)dblGetItem(table, i);
            if (sound) SfxEnvPlayer__AddEmitter(gSfxEnvPlayer, sound);
        }
    }
    table = (DatabaseTable*)dblFindSection(kChunkEnvZones, "1000", database, 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            EnvZoneDef* zone = (EnvZoneDef*)dblGetItem(table, i);
            if (zone) SfxEnvPlayer__AddZone(gSfxEnvPlayer, zone);
        }
    }
    return 1;
}

// Builds the grids of the environment player, after its sounds and zones have been added.
int Sound__BuildEnvSoundGrids()
{
    if (gSfxEnvPlayer) {
        SfxEnvPlayer__BuildEmitterGrid(gSfxEnvPlayer);
        SfxEnvPlayer__BuildZoneGrid(gSfxEnvPlayer);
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
    if (gSfx2DPlayer && name && name[0]) {
        VoiceHandle* voice = gSfx2DPlayer->CreateVoiceForSound(name);
        if (voice) {
            SfxPlayer__SetVoiceVolume(gSfx2DPlayer, voice, volume);
            SfxPlayer__SetVoicePitch(gSfx2DPlayer, voice, pitch);
            SfxPlayer__StartVoice(gSfx2DPlayer, voice);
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
    if (gSfx3DPlayer && name && name[0]) {
        VoiceHandle* voice = gSfx3DPlayer->CreateVoiceForSound(name);
        if (voice) {
            SfxPlayer__SetVoiceVolume(gSfx3DPlayer, voice, volume);
            SfxPlayer__SetVoicePitch(gSfx3DPlayer, voice, pitch);
            Sfx3DPlayer__SetVoicePositionSource(gSfx3DPlayer, voice, pos);
            Sfx3DPlayer__SetVoiceVelocitySource(gSfx3DPlayer, voice, vel);
            SfxPlayer__StartVoice(gSfx3DPlayer, voice);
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
    return Sound__Play3DAtPosWithVolumePitch(name, pos, 1.0f, 0.0f, handle);
}

// The position is copied: the sound does not follow *pos.
int Sound__Play3DAtPosWithVolumePitch(const char* name, const Vec3f* pos, float volume, float pitch, S32* handle)
{
    Sound__ClearHandle(handle);
    if (gSfx3DPlayer && name && name[0]) {
        VoiceHandle* voice = gSfx3DPlayer->CreateVoiceForSound(name);
        if (voice) {
            SfxPlayer__SetVoiceVolume(gSfx3DPlayer, voice, volume);
            SfxPlayer__SetVoicePitch(gSfx3DPlayer, voice, pitch);
            Sfx3DPlayer__SetVoicePosition(gSfx3DPlayer, voice, pos);
            SfxPlayer__StartVoice(gSfx3DPlayer, voice);
            Sound__StoreHandle(handle, voice);
            return 1;
        }
    }
    return 0;
}

// Whether the handle still has a voice.
int Sound__IsHandlePlaying(S32 handle)
{
    SfxPlayer* player = Sound__GetHandlePlayer(handle);
    if (!player) return 0;
    return SfxPlayer__HasVoice(player, (VoiceHandle*)handle);
}

// Sets the volume of a sound, 0 to 1. Returns 0 if the sound has ended.
int Sound__SetHandleVolume(S32 handle, float volume)
{
    SfxPlayer* player = Sound__GetHandlePlayer(handle);
    if (!player) return 0;
    SfxPlayer__SetVoiceVolume(player, (VoiceHandle*)handle, volume);
    return 1;
}

// Sets the pitch of a sound, in semitones. Returns 0 if the sound has ended.
int Sound__SetHandlePitch(S32 handle, float pitch)
{
    SfxPlayer* player = Sound__GetHandlePlayer(handle);
    if (!player) return 0;
    SfxPlayer__SetVoicePitch(player, (VoiceHandle*)handle, pitch);
    return 1;
}

// Sets how much of a sound goes to the reverb and how much directly to the output, each 0 to 1. Returns 0 if the sound has ended.
int Sound__SetHandleEffectSend(S32 handle, float reverb, float dry)
{
    SfxPlayer* player = Sound__GetHandlePlayer(handle);
    if (!player) return 0;
    SfxPlayer__SetVoiceEffectSend(player, (VoiceHandle*)handle, reverb, dry);
    return 1;
}

// Stops the sound and releases the handle.
void Sound__StopHandle(S32* handle)
{
    if (*handle) {
        SfxPlayer* player = Sound__GetHandlePlayer(*handle);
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

SfxEnvPlayer* Sound__GetEnvPlayer() { return gSfxEnvPlayer; }

// The player that the sound of the handle belongs to, 0 if the sound has ended.
SfxPlayer* Sound__GetHandlePlayer(S32 handle)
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
