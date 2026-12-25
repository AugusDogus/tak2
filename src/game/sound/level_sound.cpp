// The sound of a level: its banks and players, occlusion, music, voice-overs, and the volume while a voice-over runs.
#define OWNS_8006B2F0
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/camera.h"
#include "game/files.h"
#include "game/level.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/world.h"

extern "C" {
void CWorld__DuckVolume(CWorld* self, float music, float sfx, int duckMusic, int duckSfx);

// The names are pointers here.
int AddSoundAlias(CSoundMgr* sound, const char* alias, char* group) asm("Audio__CreateSoundGroupAlias");
int AddSoundGroup(CSoundMgr* sound, const char* name, int voices, int reclaim) asm("Audio__CreateSoundGroup3D");
Sfx3DPlayer* CreateSfx3DPlayer(CSoundMgr* sound, const char* name, const char* group) asm("Audio__CreateSfx3DPlayer");
int RemoveSoundGroup(CSoundMgr* sound, const char* name) asm("Audio__DestroySoundGroup");
char* GetSfx3DGroupName() asm("Sfx__Get3DGroupName");
Sound3DParams* GetSound3DParams(Sfx3DPlayer* player) asm("Sfx3DPlayer__GetParams");
int DestroySfxPlayer(CSoundMgr* sound, void* player, int) asm("Audio__DestroySfxPlayer");
int PushListener(CSoundMgr* sound, CCameraMgr* view) asm("Audio__PushLevelScope");
int PopAllListeners(CSoundMgr* sound) asm("Audio__PopAllLevelScopes");
PersistentEntry* FindNextValue(PersistentData* data, const char* name, const char* key, int level, int value, int match,
                               PersistentEntry* after) asm("PersistentData__FindNext");
}

// Opens the sound bank of the level, <first letter>\<name>, and one listener for each player.
// (For the level "none" the path is not set.)
extern "C" int CWorld__InitSound(CWorld* self) {
    char path[0x80];
    char name[0x80];
    strcpy(name, gLevels[self->setup->level].name);
    if (strcasecmp(name, "none")) sprintf(path, "%1.1s\\%s", name, name);
    Sfx__Init3D(path, 25, 16);
    AddSoundAlias(gSound, "EnvironmentalAI", GetSfx3DGroupName());
    AddSoundGroup(gSound, "Plants", 4, 3);
    Sfx3DPlayer* plants = CreateSfx3DPlayer(gSound, "plants", "Plants");
    self->environmentSounds = (SfxEnvPlayer*)plants;
    GetSound3DParams(plants)->range = 40.0f;
    PushListener(gSound, gCameraMgr);
    if (self->setup->numPlayers == 2) PushListener(gSound, &gCameraMgr[1]);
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
    Sound__RegisterEnvSoundTables((int)(DatabaseFile*)gLevelDbl[0]);
    Sound__BuildEnvSoundTrees();
}

// Undoes CWorld__InitSound.
extern "C" void CWorld__ShutdownSound(CWorld* self) {
    Audio__StopAll(gSound, 1);
    DestroySfxPlayer(gSound, self->environmentSounds, 0);
    self->environmentSounds = 0;
    RemoveSoundGroup(gSound, "Plants");
    RemoveSoundGroup(gSound, "EnvironmentalAI");
    Sfx__Shutdown3D();
    PopAllListeners(gSound);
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
    if (strlen(music)) MusicStreamQueue__Queue((char*)&gSound->music, music, 1, 4.0f, 0.0f);
}

// Flags of a voice-over. Without one it is VOICE_INTERRUPT.
enum VoiceOverFlag {
    VOICE_INTERRUPT = 0x1,              // stops the one that runs
    VOICE_WAIT = 0x2,                   // comes after the ones that run or wait; the code does not test it
    VOICE_IF_SILENT = 0x4,              // only if none runs or waits
    VOICE_ONCE = 0x8,                   // the next six limit how often it is heard, see VoiceOverScope
    VOICE_ONCE_PER_LEVEL = 0x10,
    VOICE_ONCE_PER_LOAD = 0x20,
    VOICE_THRICE = 0x40,
    VOICE_THRICE_PER_LEVEL = 0x80,
    VOICE_THRICE_PER_LOAD = 0x100,
    VOICE_COUNTED = 0x1F8,
    VOICE_YIELDS = 0x200,               // the next one without this flag stops it
    VOICE_REVERB = 0x400,
    VOICE_NO_DUCKING = 0x800            // the music stays loud
};

// The value of a persistent entry "voiceover" is the scope and, in the low byte, how often the line was played.
enum VoiceOverScope {
    VOICE_SCOPE_GAME = 0x100,           // never forgotten
    VOICE_SCOPE_LEVEL = 0x200,          // the count starts again when a level loads
    VOICE_SCOPE_LOAD = 0x300,           // and when a saved game is read
    VOICE_SCOPE_MASK = 0xFF00
};

// How many voice-overs run or wait.
static inline int NumVoiceOvers(CSoundMgr* sound) { return (sound->dialog.stream != 0) + sound->dialog.requests.count; }

// Plays a voice-over line; returns 0 if the flags forbid it. Counts the line and lowers the music.
// voiceOverLocked says that the last line had VOICE_YIELDS; a line that stops such a one ignores its own limit.
extern "C" int CWorld__PlayVoiceOver(CWorld* self, const char* name, unsigned flags) {
    int play = 1;
    int stop = 0;
    PersistentEntry* entry = (PersistentEntry*)PersistentData__FindFirst(&gGame->persistentData, "voiceover", name, -1, 0, MATCH_NAME | MATCH_KEY);
    int value = 0;
    if (entry) value = entry->value;
    int count = value & 0xFF;
    int scope = value & VOICE_SCOPE_MASK;
    int newScope = 0;
    if (flags == 0) flags = VOICE_INTERRUPT;
    if (self->voiceOverLocked && !(flags & VOICE_YIELDS)) {
        stop = 1;
    } else if (flags & VOICE_ONCE) {
        if (scope == VOICE_SCOPE_GAME && count > 0) play = 0;
        newScope = VOICE_SCOPE_GAME;
    } else if (flags & VOICE_ONCE_PER_LEVEL) {
        if (scope <= VOICE_SCOPE_LEVEL && count > 0) play = 0;
        newScope = VOICE_SCOPE_LEVEL;
    } else if (flags & VOICE_ONCE_PER_LOAD) {
        if (scope == VOICE_SCOPE_LOAD && count > 0) play = 0;
        newScope = VOICE_SCOPE_LOAD;
    } else if (flags & VOICE_THRICE) {
        if (scope == VOICE_SCOPE_GAME && count > 2) play = 0;
        newScope = VOICE_SCOPE_GAME;
    } else if (flags & VOICE_THRICE_PER_LEVEL) {
        if (scope <= VOICE_SCOPE_LEVEL && count > 2) play = 0;
        newScope = VOICE_SCOPE_LEVEL;
    } else if (flags & VOICE_THRICE_PER_LOAD) {
        if (scope == VOICE_SCOPE_LOAD && count > 2) play = 0;
        newScope = VOICE_SCOPE_LOAD;
    }
    if (flags & VOICE_IF_SILENT) {
        if (NumVoiceOvers(gSound)) play = 0;
    } else if (flags & VOICE_INTERRUPT) {
        stop = 1;
    }
    if (stop) StreamQueue__FadeOut(&gSound->dialog, 0.0f);
    if (play) {
        float reverb;
        if (flags & VOICE_REVERB) reverb = 1.0f;
        else reverb = 0.0f;
        DialogStreamQueue__Queue((char*)&gSound->dialog, (char*)name, 0, 0.0f, reverb);
        if (entry || (flags & VOICE_COUNTED)) {
            count++;
            if (count > 0xFF) count = 0xFF;
            value = newScope | count;
            if (entry) entry->value = value;
            else PersistentData__SetValue(&gGame->persistentData, "voiceover", name, -1, value);
        }
        if (flags & VOICE_YIELDS) self->voiceOverLocked = 1;
        else self->voiceOverLocked = 0;
        if (!(flags & VOICE_NO_DUCKING)) CWorld__DuckVolume(self, 0.5f, 0.6f, 1, 0);
        return 1;
    }
    return 0;
}

// Sets the play count of all voice-overs with this scope back to 0.
extern "C" void CWorld__ResetVoiceOverCounts(CWorld* self, int scope) {
    for (PersistentEntry* entry = (PersistentEntry*)PersistentData__FindFirst(&gGame->persistentData, "voiceover", "", -1, 0, MATCH_NAME); entry;
         entry = FindNextValue(&gGame->persistentData, "voiceover", "", -1, 0, MATCH_NAME, entry)) {
        int value = entry->value & VOICE_SCOPE_MASK;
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
