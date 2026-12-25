// The sound manager ("Audio"): music and dialog queues, volumes, banks, sound groups with their aliases, and players.
#define OWNS_8025A980
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"
#include "math/geom.h"

inline void* operator new(unsigned, void* p) { return p; }
// Retail inlines this destructor in the one of the manager.
inline DialogStreamQueue::~DialogStreamQueue() {}

// Aliases are tested for null before they are deleted, which plain delete leaves out for a class without destructor.
template <> inline void RingRef<SoundGroupAlias>::Clear() {
    if (owns) {
        unsigned n = r->count;
        for (unsigned i = 0; i < n; i++) {
            SoundGroupAlias* alias = r->Get(i);
            if (alias) delete alias;
        }
    }
    r->Clear();
}
template <> inline int RingRef<SoundGroupAlias>::Delete(int i) {
    if (owns) {
        GP(SoundGroupAlias)* p = Slot(i);
        if (p) {
            SoundGroupAlias* alias = *p;
            if (alias) delete alias;
        }
    }
    return r->RemoveAt(i);
}

// The word has no known meaning; the manager sets it in its pools.
template <class T> static inline void SetPoolWord(NodePool<T>* pool, int value) { pool->unk_0C = value; }

struct DatabaseChunk;               // game/files.h

extern "C" {
extern const char lbl_803821D0[];    // vtable of DialogStreamQueue

// Constructors and a few functions with their real types.
SoundDriver* CreateSoundDriver(int arg, const char* path) asm("SoundDriver__Create");
int LoadBankFromImage(SoundDriver* driver, SoundBankFile* file, DatabaseChunk* chunk, SoundBank** bank) asm("SoundDriver__LoadBankFromImage");
VoiceReclaim* GetVoiceReclaim(int policy) asm("VoiceReclaim__Get");
SoundGroup2D* SoundGroup2D_Construct(void* self, const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim) asm("SoundGroup2D__Construct");
SoundGroup3D* SoundGroup3D_Construct(void* self, const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim) asm("SoundGroup3D__Construct");
SoundGroupAlias* SoundGroupAlias_Construct(void* self, const char* name, SoundGroup* group) asm("SoundGroupAlias__Construct");
const char* SoundGroupAlias_GetName(SoundGroupAlias* self) asm("SoundGroupAlias__GetName");
SoundGroup* SoundGroupAlias_GetGroup(SoundGroupAlias* self) asm("SoundGroupAlias__GetGroup");
const char* SoundGroup_GetName(SoundGroup* self) asm("SoundGroup__GetName");
int SoundGroup_GetMaxChannels(SoundGroup* self) asm("SoundGroup__GetMaxChannels");
void SoundGroup_Pause(SoundGroup* self) asm("SoundGroup__Pause");
void SoundGroup_Resume(SoundGroup* self) asm("SoundGroup__Resume");
void SoundGroup_Update(SoundGroup* self) asm("SoundGroup__Update");
Sfx2DPlayer* Sfx2DPlayer_Construct(void* self, const char* name, SoundDriver* driver, SoundGroup* group) asm("Sfx2DPlayer__Construct");
Sfx3DPlayer* Sfx3DPlayer_Construct(void* self, const char* name, SoundDriver* driver, SoundGroup* group) asm("Sfx3DPlayer__Construct");
ActorSfxPlayer* ActorSfxPlayer_Construct(void* self, const char* name, SoundDriver* driver, SoundGroup* group) asm("ActorSfxPlayer__Construct");
SfxEnvPlayer* SfxEnvPlayer_Construct(void* self, const char* name, SoundDriver* driver, SoundGroup* group) asm("SfxEnvPlayer__Construct");
int SfxPlayer_IsFinishing(SfxPlayer* self) asm("SfxPlayer__IsFinishing");
int SfxPlayer_IsDone(SfxPlayer* self) asm("SfxPlayer__IsDone");
const char* SfxPlayer_GetName(SfxPlayer* self) asm("SfxPlayer__GetName");
// The driver ignores the argument that the declaration in functions.h has; this call does not pass one.
void CreateVoiceHandlePool() asm("VoiceHandle__CreatePool");

void Audio__Shutdown(CSoundMgr* self);
void Audio__StopAll(CSoundMgr* self, int keepGroups);
float Audio__GetMasterDialogVolume(CSoundMgr* self);
int Audio__GetMaxChannels(CSoundMgr* self);
int Audio__GetAllocatedChannels(CSoundMgr* self);
SoundGroup* Audio__FindSoundGroup(CSoundMgr* self, const char* name);
SoundGroupAlias* Audio__FindSoundGroupAlias(CSoundMgr* self, const char* name);
void Audio__RecycleSoundGroup(CSoundMgr* self, SoundGroup* group);

static inline void ConstructDialogQueue(DialogStreamQueue* queue) {
    StreamQueue__Construct(queue);
    OFF(const char*, queue, 0xB0) = lbl_803821D0;
}

CSoundMgr* CSoundMgr__ctor(CSoundMgr* self) {
    MusicStreamQueue__Construct(&self->music);
    ConstructDialogQueue(&self->dialog);
    new (&self->groups) RingRef<SoundGroup>(8, 4);
    new (&self->aliases) RingRef<SoundGroupAlias>(8, 4);
    new (&self->pool2D) NodePool<SoundGroup2D>(4, 8);
    new (&self->pool3D) NodePool<SoundGroup3D>(8, 16);
    new (&self->aliasPool) NodePool<SoundGroupAlias>(4, 8);
    new (&self->players) List<SfxPlayer>;
    self->groups.r->f14 = 1;
    self->aliases.r->f14 = 1;
    SetPoolWord(&self->pool2D, 1);
    SetPoolWord(&self->pool3D, 1);
    SetPoolWord(&self->aliasPool, 1);
    self->paused = 0;
    StreamQueue__SetPath(&self->music, "music");
    StreamQueue__SetPath(&self->dialog, "dialog");
    return self;
}
}

CSoundMgr::~CSoundMgr() { Audio__Shutdown(this); }

extern "C" {
// Creates the driver; 0 if that fails. arg goes to SoundDriver::Initialize.
int Audio__InitializeDriver(CSoundMgr* self, int arg) {
    self->driver = CreateSoundDriver(arg, self->path);
    if (self->driver == 0) return 0;
    CreateVoiceHandlePool();
    self->music.Initialize(self->driver);
    self->dialog.Initialize(self->driver);
    return 1;
}

void Audio__Shutdown(CSoundMgr* self) {
    Audio__StopAll(self, 0);
    self->dialog.Shutdown();
    self->music.Shutdown();
    VoiceHandle__DestroyPool();
    if (self->driver) self->driver->Shutdown();
    self->driver = 0;
}

// Pauses the dialog, all sound groups and, if asked, the music.
void Audio__Pause(CSoundMgr* self, int withMusic) {
    self->paused = 1;
    if (withMusic) StreamQueue__SetPaused(&self->music, 1);
    StreamQueue__SetPaused(&self->dialog, 1);
    for (int i = 0; i < self->groups.Count(); i++) SoundGroup_Pause(self->groups.At(i));
}

// Undoes Audio__Pause.
void Audio__Resume(CSoundMgr* self, int withMusic) {
    if (self->paused) {
        self->paused = 0;
        for (int i = 0; i < self->groups.Count(); i++) SoundGroup_Resume(self->groups.At(i));
        StreamQueue__SetPaused(&self->dialog, 0);
        if (withMusic) StreamQueue__SetPaused(&self->music, 0);
    }
}

// Stops the streams and all voices and deletes the players that were ending.
// Unless keepGroups is set, all players, aliases, groups and banks go as well.
void Audio__StopAll(CSoundMgr* self, int keepGroups) {
    StreamQueue__FadeOut(&self->music, 0.0f);
    StreamQueue__Kill(&self->music);
    StreamQueue__FadeOut(&self->dialog, 0.0f);
    StreamQueue__Kill(&self->dialog);
    SfxPlayer* next;
    for (SfxPlayer* player = self->players.head; player; player = next) {
        next = player->next;
        if (SfxPlayer_IsFinishing(player) || SfxPlayer_IsDone(player)) self->players.Delete(player);
        else SfxPlayer__StopAllVoices(player);
    }
    if (!keepGroups) {
        for (SfxPlayer* player = self->players.head; player; player = self->players.head) self->players.Delete(player);
        int i;
        for (i = 0; i < self->aliases.Count(); i++) self->aliasPool.Free(self->aliases.At(i));
        self->aliases.Clear();
        for (i = 0; i < self->groups.Count(); i++) Audio__RecycleSoundGroup(self, self->groups.At(i));
        self->groups.Clear();
        if (self->driver) self->driver->UnloadAllBanks();
        VoiceHandle__ResetPool();
    }
    if (self->driver) {
        self->driver->SetReverbEnvironment(1, 0.0f);
        if (self->driver) self->driver->Update();
    }
}

int Audio__SetMasterSfxVolume(CSoundMgr* self, float volume) {
    SoundDriver__SetMasterVolume(Clamp(volume, 0.0f, 1.0f));
    return 1;
}

// The master volume of the sound effects.
float Audio__GetMasterSfxVolume(CSoundMgr* self) { return SoundDriver__GetMasterVolume(); }

int Audio__SetMasterMusicVolume(CSoundMgr* self, float volume) {
    return StreamQueue__SetVolume(&self->music, Clamp(volume, 0.0f, 1.0f));
}

// The master volume of the music.
float Audio__GetMasterMusicVolume(CSoundMgr* self) { return self->music.volume; }

int Audio__SetMasterDialogVolume(CSoundMgr* self, float volume) {
    if (volume != Audio__GetMasterDialogVolume(self))
        DebugPrintf("Master dialog volume changed from %3.2f to %3.2f\n", Audio__GetMasterDialogVolume(self), volume);
    return StreamQueue__SetVolume(&self->dialog, Clamp(volume, 0.0f, 1.0f));
}

// The master volume of the dialog.
float Audio__GetMasterDialogVolume(CSoundMgr* self) { return self->dialog.volume; }

// SoundDriver::outputMode, 1: stereo.
int Audio__GetOutputMode(CSoundMgr* self) { return self->driver->GetOutputMode(); }

void Audio__SetOutputMode(CSoundMgr* self, int mode) { self->driver->SetOutputMode(mode); }

// Adds a listener with this view.
int Audio__PushLevelScope(CSoundMgr* self, Mtx44* view) {
    int result;
    if (self->driver) result = self->driver->PushLevelScope(view);
    else result = 0;
    return result;
}

int Audio__PopAllLevelScopes(CSoundMgr* self) {
    int result;
    if (self->driver) result = self->driver->PopAllLevelScopes();
    else result = 0;
    return result;
}

// Makes a bank of the file image in a database chunk (type 0x302); 0 if that fails.
int Audio__LoadBankFromImage(CSoundMgr* self, SoundBankFile* file, DatabaseChunk* chunk, SoundBank** bank) {
    int result;
    if (self->driver) result = LoadBankFromImage(self->driver, file, chunk, bank);
    else result = 0;
    return result;
}

void* Audio__LoadBank(CSoundMgr* self, const char* name) {
    void* bank;
    if (self->driver) bank = self->driver->LoadBank(name);
    else bank = 0;
    return bank;
}

int Audio__UnloadBank(CSoundMgr* self, SoundBank* bank) {
    int result;
    if (self->driver) result = self->driver->UnloadBank(bank);
    else result = 1;
    return result;
}

// Creates a 2D group, unless a group or alias has this name; 0 without memory. reclaim is a VoiceReclaimPolicy.
int Audio__CreateSoundGroup2D(CSoundMgr* self, const char* name, int maxChannels, int reclaim) {
    if (Audio__FindSoundGroup(self, name)) return 1;
    SoundGroup2D* node = self->pool2D.Alloc();
    if (!node) return 0;
    SoundGroup* group = SoundGroup2D_Construct(node, name, self->driver, maxChannels, GetVoiceReclaim(reclaim));
    self->groups.Add(group);
    DebugPrintf("2D Group %s created using %d channels. %d of %d channels used. %s\n", name, maxChannels, Audio__GetAllocatedChannels(self),
                Audio__GetMaxChannels(self),
                Audio__GetAllocatedChannels(self) > Audio__GetMaxChannels(self) ? "WARNING channels overallocated!!!!" : "");
    return 1;
}

// The same for a 3D group.
int Audio__CreateSoundGroup3D(CSoundMgr* self, const char* name, int maxChannels, int reclaim) {
    if (Audio__FindSoundGroup(self, name)) return 1;
    SoundGroup3D* node = self->pool3D.Alloc();
    if (!node) return 0;
    SoundGroup* group = SoundGroup3D_Construct(node, name, self->driver, maxChannels, GetVoiceReclaim(reclaim));
    self->groups.Add(group);
    DebugPrintf("3D Group %s created using %d channels. %d of %d channels used. %s\n", name, maxChannels, Audio__GetAllocatedChannels(self),
                Audio__GetMaxChannels(self),
                Audio__GetAllocatedChannels(self) > Audio__GetMaxChannels(self) ? "WARNING channels overallocated!!!!" : "");
    return 1;
}

// Gives a group a second name; 0 if there is no such group.
int Audio__CreateSoundGroupAlias(CSoundMgr* self, const char* name, const char* groupName) {
    if (Audio__FindSoundGroupAlias(self, name)) return 1;
    SoundGroup* group = Audio__FindSoundGroup(self, groupName);
    SoundGroupAlias* node;
    if (!group || !(node = self->aliasPool.Alloc())) return 0;
    SoundGroupAlias* alias = SoundGroupAlias_Construct(node, name, group);
    self->aliases.Add(alias);
    return 1;
}

// Removes the alias or, if there is none, the group with this name; 0 if neither exists.
int Audio__DestroySoundGroup(CSoundMgr* self, const char* name) {
    int i;
    for (i = 0; i < self->aliases.Count(); i++) {
        if (!strcasecmp(SoundGroupAlias_GetName(self->aliases.At(i)), name)) {
            self->aliasPool.Free(self->aliases.At(i));
            self->aliases.Delete(i);
            return 1;
        }
    }
    for (i = 0; i < self->groups.Count(); i++) {
        if (!strcasecmp(SoundGroup_GetName(self->groups.At(i)), name)) {
            Audio__RecycleSoundGroup(self, self->groups.At(i));
            self->groups.Delete(i);
            return 1;
        }
    }
    return 0;
}

int Audio__GetMaxChannels(CSoundMgr* self) {
    int result;
    if (self->driver) result = self->driver->GetMaxChannels();
    else result = 0;
    return result;
}

// The number of channels that all groups together may use.
int Audio__GetAllocatedChannels(CSoundMgr* self) {
    int sum = 0;
    for (int i = 0; i < self->groups.Count(); i++) sum += SoundGroup_GetMaxChannels(self->groups.At(i));
    return sum;
}

SfxPlayer* Audio__CreateSfx2DPlayer(CSoundMgr* self, const char* name, const char* groupName) {
    if (!self->driver) return 0;
    SoundGroup* group = Audio__FindSoundGroup(self, groupName);
    if (!group) return 0;
    SfxPlayer* player = Sfx2DPlayer_Construct(operator new(sizeof(Sfx2DPlayer)), name, self->driver, group);
    if (!player) return 0;
    self->players.AddTail(player);
    return player;
}

// Creates a Sfx3DPlayer.
SfxPlayer* Audio__CreateSfx3DPlayer(CSoundMgr* self, const char* name, const char* groupName) {
    if (!self->driver) return 0;
    SoundGroup* group = Audio__FindSoundGroup(self, groupName);
    if (!group) return 0;
    SfxPlayer* player = Sfx3DPlayer_Construct(operator new(sizeof(Sfx3DPlayer)), name, self->driver, group);
    if (!player) return 0;
    self->players.AddTail(player);
    return player;
}

// Creates an ActorSfxPlayer.
SfxPlayer* Audio__CreateActorSfxPlayer(CSoundMgr* self, const char* name, const char* groupName) {
    if (!self->driver) return 0;
    SoundGroup* group = Audio__FindSoundGroup(self, groupName);
    if (!group) return 0;
    SfxPlayer* player = ActorSfxPlayer_Construct(operator new(sizeof(ActorSfxPlayer)), name, self->driver, group);
    if (!player) return 0;
    self->players.AddTail(player);
    return player;
}

SfxPlayer* Audio__CreateSfxEnvPlayer(CSoundMgr* self, const char* name, const char* groupName) {
    if (!self->driver) return 0;
    SoundGroup* group = Audio__FindSoundGroup(self, groupName);
    if (!group) return 0;
    SfxPlayer* player = SfxEnvPlayer_Construct(operator new(sizeof(SfxEnvPlayer)), name, self->driver, group);
    if (!player) return 0;
    self->players.AddTail(player);
    return player;
}

// The player with this name, or 0.
SfxPlayer* Audio__FindSfxPlayer(CSoundMgr* self, const char* name) {
    for (SfxPlayer* player = self->players.head; player; player = player->next) {
        if (!strcasecmp(SfxPlayer_GetName(player), name)) return player;
    }
    return 0;
}

// Deletes a player, or lets it end with its last voice if finishVoices is set.
int Audio__DestroySfxPlayer(CSoundMgr* self, SfxPlayer* player, int finishVoices) {
    if (!player) return 0;
    if (finishVoices == 0) self->players.Delete(player);
    else player->Activate();
    return 1;
}

// Once per frame: driver, streams, players (those that are done are deleted) and groups.
void Audio__Update(CSoundMgr* self) {
    if (self->driver) {
        self->driver->Update();
        self->music.Update();
        self->dialog.Update();
        SfxPlayer* next;
        for (SfxPlayer* player = self->players.head; player; player = next) {
            next = player->next;
            player->Update();
            if (SfxPlayer_IsDone(player)) self->players.Delete(player);
        }
        int count = self->groups.Count();
        for (int i = 0; i < count; i++) SoundGroup_Update(self->groups.Get(i));
    }
}

void Audio__SuspendForMovie(CSoundMgr* self) {
    if (self->driver) self->driver->SuspendForMovie();
}

void Audio__ResumeAfterMovie(CSoundMgr* self) {
    if (self->driver) self->driver->ResumeAfterMovie();
}

// The group with this name or alias, or 0.
SoundGroup* Audio__FindSoundGroup(CSoundMgr* self, const char* name) {
    int i;
    for (i = 0; i < self->groups.Count(); i++) {
        if (!strcasecmp(SoundGroup_GetName(self->groups.Get(i)), name)) return self->groups.Get(i);
    }
    for (i = 0; i < self->aliases.Count(); i++) {
        if (!strcasecmp(SoundGroupAlias_GetName(self->aliases.Get(i)), name)) return SoundGroupAlias_GetGroup(self->aliases.Get(i));
    }
    return 0;
}

// The alias with this name, or 0.
SoundGroupAlias* Audio__FindSoundGroupAlias(CSoundMgr* self, const char* name) {
    for (int i = 0; i < self->aliases.Count(); i++) {
        if (strcasecmp(SoundGroupAlias_GetName(self->aliases.At(i)), name) == 0) return self->aliases.At(i);
    }
    return 0;
}

// Destroys a group and gives it back to its pool.
void Audio__RecycleSoundGroup(CSoundMgr* self, SoundGroup* group) {
    if (group) {
        if (group->GetKind() == kSound2D) self->pool2D.Free((SoundGroup2D*)group);
        else self->pool3D.Free((SoundGroup3D*)group);
    }
}
}
