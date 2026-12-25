// The sound of a level: its banks and players, occlusion, music, voice-overs, and the volume while a voice-over runs.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/camera.h"
#include "game/files.h"
#include "game/level.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/world.h"

// Opens the sound bank of the level, <first letter>\<name>, and one listener for each player.
// (For the level "none" the path is not set.)
extern "C" int CWorld__InitSound(CWorld* self) {
    char path[0x80];
    char name[0x80];
    strcpy(name, gLevels[self->setup->level].name);
    if (strcasecmp(name, "none")) sprintf(path, "%1.1s\\%s", name, name);
    Sfx__Init3D(path, 25, 16);
    Audio__CreateSoundGroupAlias(gSound, "EnvironmentalAI", Sfx__Get3DGroupName());
    Audio__CreateSoundGroup3D(gSound, "Plants", 4, kReclaimQuietest);
    Sfx3DPlayer* plants = Audio__CreateSfx3DPlayer(gSound, "plants", "Plants");
    self->plantSounds = plants;
    Sfx3DPlayer__GetParams(plants)->range = 40.0f;
    Audio__PushListener(gSound, &gCameraMgr->view);
    if (self->setup->numPlayers == 2) Audio__PushListener(gSound, &gCameraMgr[1].view);
    return 1;
}

// How the first 20 surface types change a sound behind them (volume, pitch), and the environment sounds of the level.
extern "C" void CWorld__InitSoundOcclusion(CWorld* self) {
    Sfx__SetSurfaceOcclusion(0, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(1, 0.75f, 1.0f);
    Sfx__SetSurfaceOcclusion(2, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(3, 0.75f, 1.0f);
    Sfx__SetSurfaceOcclusion(4, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(5, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(6, 0.4f, 1.0f);
    Sfx__SetSurfaceOcclusion(7, 0.4f, 1.0f);
    Sfx__SetSurfaceOcclusion(8, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(9, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(10, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(11, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(12, 0.9f, 1.0f);
    Sfx__SetSurfaceOcclusion(13, 0.9f, 1.0f);
    Sfx__SetSurfaceOcclusion(14, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(15, 0.5f, 1.0f);
    Sfx__SetSurfaceOcclusion(16, 1.0f, 1.0f);
    Sfx__SetSurfaceOcclusion(17, 1.0f, 1.0f);
    Sfx__SetSurfaceOcclusion(18, 1.0f, 1.0f);
    Sfx__SetSurfaceOcclusion(19, 0.9f, 1.0f);
    Sfx__SetSurfaceOcclusion(19, 1.0f, 1.0f);        // replaces the line before
    Sfx__SetOcclusionEnabled(1);
    Sound__RegisterEnvSoundTables(gDataPath.database);
    Sound__BuildEnvSoundGrids();
}

#ifdef WHOLE_UNIT
// The numbers of three functions that nothing used; the code is a guess.
void CWorld__Dropped2() {
    StreamQueue__FadeOut(&gSound->music, 0.0f);
    StreamQueue__SetVolume(&gSound->music, 1.0f);
}
void CWorld__Dropped3(const char* music) { MusicStreamQueue__Queue(&gSound->music, music, 1, 1.0f, 0.0f); }
void CWorld__Dropped4(const char* line) { DialogStreamQueue__Queue(&gSound->dialog, line, 0, 1.0f, 0.0f); }
#endif

// Undoes CWorld__InitSound.
extern "C" void CWorld__ShutdownSound(CWorld* self) {
    Audio__StopAll(gSound, 1);
    Audio__DestroySfxPlayer(gSound, self->plantSounds, 0);
    self->plantSounds = 0;
    Audio__DestroySoundGroup(gSound, "Plants");
    Audio__DestroySoundGroup(gSound, "EnvironmentalAI");
    Sfx__Shutdown3D();
    Audio__PopAllListeners(gSound);
}

// Starts the music of the level. restart: ends the current music first, over a second.
extern "C" void CWorld__StartMusic(CWorld* self, int restart) {
    if (restart) {
        StreamQueue__FadeOut(&gSound->music, 1.0f);
        MusicStreamQueue* queue = &gSound->music;
        queue->cycle = 0;
        queue->delayFrames = 30;
    }
    StreamQueue__SetVolume(&gSound->music, gGame->setup.musicVolume);
    StreamQueue__ClearPending(&gSound->music);
    const char* music = gLevels[self->setup->level].music;
    if (strlen(music)) MusicStreamQueue__Queue(&gSound->music, music, 1, 4.0f, 0.0f);
}

// How many voice-overs run or wait.
static inline int NumVoiceOvers(CSoundMgr* sound) { return (sound->dialog.stream != 0) + sound->dialog.requests.count; }

// Plays a voice-over line; returns 0 if the flags forbid it. Counts the line and lowers the music.
// voiceOverLocked says that the last line had kVoiceOverYields; a line that stops such a one ignores its own limit.
extern "C" int CWorld__PlayVoiceOver(CWorld* self, const char* name, unsigned flags) {
    int play = 1;
    int stop = 0;
    PersistentEntry* entry = (PersistentEntry*)PersistentData__FindFirst(&gGame->persistentData, "voiceover", name, -1, 0, MATCH_NAME | MATCH_KEY);
    int value = 0;
    if (entry) value = entry->value;
    int count = value & 0xFF;
    int scope = value & kVoiceOverScopeMask;
    int newScope = 0;
    if (flags == 0) flags = kVoiceOverInterrupt;
    if (self->voiceOverLocked && !(flags & kVoiceOverYields)) {
        stop = 1;
    } else if (flags & kVoiceOverOnce) {
        if (scope == kVoiceOverScopeGame && count > 0) play = 0;
        newScope = kVoiceOverScopeGame;
    } else if (flags & kVoiceOverOncePerLevel) {
        if (scope <= kVoiceOverScopeLevel && count > 0) play = 0;
        newScope = kVoiceOverScopeLevel;
    } else if (flags & kVoiceOverOncePerLoad) {
        if (scope == kVoiceOverScopeLoad && count > 0) play = 0;
        newScope = kVoiceOverScopeLoad;
    } else if (flags & kVoiceOverThrice) {
        if (scope == kVoiceOverScopeGame && count > 2) play = 0;
        newScope = kVoiceOverScopeGame;
    } else if (flags & kVoiceOverThricePerLevel) {
        if (scope <= kVoiceOverScopeLevel && count > 2) play = 0;
        newScope = kVoiceOverScopeLevel;
    } else if (flags & kVoiceOverThricePerLoad) {
        if (scope == kVoiceOverScopeLoad && count > 2) play = 0;
        newScope = kVoiceOverScopeLoad;
    }
    if (flags & kVoiceOverIfSilent) {
        if (NumVoiceOvers(gSound)) play = 0;
    } else if (flags & kVoiceOverInterrupt) {
        stop = 1;
    }
    if (stop) StreamQueue__FadeOut(&gSound->dialog, 0.0f);
    if (play) {
        float reverb;
        if (flags & kVoiceOverReverb) reverb = 1.0f;
        else reverb = 0.0f;
        DialogStreamQueue__Queue(&gSound->dialog, name, 0, 0.0f, reverb);
        if (entry || (flags & kVoiceOverCounted)) {
            count++;
            if (count > 0xFF) count = 0xFF;
            value = newScope | count;
            if (entry) entry->value = value;
            else PersistentData__SetValue(&gGame->persistentData, "voiceover", name, -1, value);
        }
        if (flags & kVoiceOverYields) self->voiceOverLocked = 1;
        else self->voiceOverLocked = 0;
        if (!(flags & kVoiceOverNoDucking)) CWorld__DuckVolume(self, 0.5f, 0.6f, 1, 0);
        return 1;
    }
    return 0;
}

// Sets the play count of all voice-overs with this scope back to 0.
extern "C" void CWorld__ResetVoiceOverCounts(CWorld* self, int scope) {
    for (PersistentEntry* entry = (PersistentEntry*)PersistentData__FindFirst(&gGame->persistentData, "voiceover", "", -1, 0, MATCH_NAME); entry;
         entry = PersistentData__FindNext(&gGame->persistentData, "voiceover", "", -1, 0, MATCH_NAME, entry)) {
        int value = entry->value & kVoiceOverScopeMask;
        if (value == scope) entry->value = value;
    }
    self->voiceOverLocked = 0;
}

// Lowers the music or the sound effects to a part of their volume until the voice-over ends.
extern "C" void CWorld__DuckVolume(CWorld* self, float music, float sfx, int duckMusic, int duckSfx) {
    if (!duckMusic && !duckSfx) return;
    if (duckMusic) self->duckFlags = (self->duckFlags & ~(DUCK_MUSIC_WAIT | DUCK_MUSIC_UP)) | DUCK_MUSIC_DOWN;
    if (duckSfx) self->duckFlags = (self->duckFlags & ~(DUCK_SFX_WAIT | DUCK_SFX_UP)) | DUCK_SFX_DOWN;
    self->duckMusic = music;
    self->duckSfx = sfx;
}

// Moves the lowered volumes, once per frame. Each way takes half a second.
extern "C" void CWorld__UpdateDucking(CWorld* self) {
    if (self->duckFlags == 0) return;
    float dt = gTime.dt;
    if (dt == 0.0f) return;
    float speed, full, volume, low;
    if (self->duckFlags & DUCK_MUSIC_DOWN) {
        full = gGame->setup.musicVolume;
        speed = (1.0f - self->duckMusic) * full * 2.0f;
        volume = Audio__GetMasterMusicVolume(gSound) - speed * dt;
        low = self->duckMusic * full;
        if (volume <= low) {
            volume = low;
            self->duckFlags = (self->duckFlags & ~DUCK_MUSIC_DOWN) | DUCK_MUSIC_WAIT;
        }
        Audio__SetMasterMusicVolume(gSound, volume);
    }
    if (self->duckFlags & DUCK_SFX_DOWN) {
        full = gGame->setup.sfxVolume;
        speed = (1.0f - self->duckSfx) * full * 2.0f;
        volume = Audio__GetMasterSfxVolume(gSound) - speed * dt;
        low = self->duckSfx * full;
        if (volume <= low) {
            volume = low;
            self->duckFlags = (self->duckFlags & ~DUCK_SFX_DOWN) | DUCK_SFX_WAIT;
        }
        Audio__SetMasterSfxVolume(gSound, volume);
    }
    if ((self->duckFlags & (DUCK_MUSIC_DOWN | DUCK_MUSIC_WAIT | DUCK_SFX_DOWN | DUCK_SFX_WAIT)) && gSound->dialog.stream == 0) {
        if (self->duckFlags & (DUCK_MUSIC_DOWN | DUCK_MUSIC_WAIT))
            self->duckFlags = (self->duckFlags & ~(DUCK_MUSIC_DOWN | DUCK_MUSIC_WAIT)) | DUCK_MUSIC_UP;
        if (self->duckFlags & (DUCK_SFX_DOWN | DUCK_SFX_WAIT))
            self->duckFlags = (self->duckFlags & ~(DUCK_SFX_DOWN | DUCK_SFX_WAIT)) | DUCK_SFX_UP;
    }
    if (self->duckFlags & DUCK_MUSIC_UP) {
        full = gGame->setup.musicVolume;
        speed = (1.0f - self->duckMusic) * full * 2.0f;
        volume = speed * dt + Audio__GetMasterMusicVolume(gSound);
        if (volume >= full) {
            volume = full;
            self->duckFlags &= ~DUCK_MUSIC_UP;
        }
        Audio__SetMasterMusicVolume(gSound, volume);
    }
    if (self->duckFlags & DUCK_SFX_UP) {
        full = gGame->setup.sfxVolume;
        speed = (1.0f - self->duckSfx) * full * 2.0f;
        volume = speed * dt + Audio__GetMasterSfxVolume(gSound);
        if (volume >= full) {
            volume = full;
            self->duckFlags &= ~DUCK_SFX_UP;
        }
        Audio__SetMasterSfxVolume(gSound, volume);
    }
}

#include "math/plain_calls_end.h"
