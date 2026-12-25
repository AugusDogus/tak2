// The models that the avatar can take on: loading them with their animations and changing from one to another.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/texture.h"

// Row of the table of guises. The files are in the directory of the character unless the name has a path.
struct GuiseInfo {
    GP(const char) name;
    S32 item;                           // 0x04, AvatarItem that brings the guise, 0 for none
    GP(const char) model;               // 0x08
    GP(const char) motion;              // 0x0C
    GP(const char) motion2;             // 0x10
    GP(const char) motion3;             // 0x14
    GFN(int, remapAnimation, (int animation)); // 0x18, for CAvatar::remapAnimation, the animals have their own
};

extern "C" {
int SetModelName(ModelRef* model, const char* path) asm("ModelRef__Register");
int LoadMotion(LoadContext* files, ts_Actor* ts, const char* motion, const char* motion2, int, const char* motion3, int)
    asm("LoadContext__LoadActorMotion");
void* memset(void*, int, unsigned);
}

static const GuiseInfo kGuises[GUISE_COUNT] = {
    { "None", 0, "dave", "dave", "dave", "dave2", 0 },
    { "Chicken Suit", AVATAR_ITEM_CHICKEN_SUIT, "chickendave", "dave", "chickendave", "", 0 },
    { "Fish", 0, "takfish", "takfish", "takfish", "", 0 },
    { "Gremlin", 0, "replace\\gremlin", "gremlindave", "gremlindave", "", 0 },
    { "Dance", 0, "dave", "davedance", "davedance", "davedance2", 0 },
    { "Chicken", 0, "replace\\chicken", "environ\\chicken\\chicken", "environ\\chicken\\chicken", "", Guise__MapChickenAnimation },
    { "Rhino", 0, "replace\\rhino", "environ\\rhino\\rhino", "environ\\rhino\\rhino", "", Guise__MapRhinoAnimation },
    { "Sheep", 0, "replace\\sheep", "environ\\sheep\\sheep", "environ\\sheep\\sheep", "", Guise__MapSheepAnimation },
    { "Bear", AVATAR_ITEM_BEAR, "replace\\bear", "environ\\bear\\bear", "bearTak", "", 0 },
    { "Squirrel", AVATAR_ITEM_SQUIRREL, "replace\\squirrel", "environ\\squirrel\\squirrel", "squirrelTak", "", 0 },
    { "Frog", AVATAR_ITEM_FROG, "replace\\frog", "environ\\frog\\frog", "frogTak", "", 0 },
    { "Boar", AVATAR_ITEM_BOAR, "replace\\boar", "environ\\boar\\boar", "boarTak", "", 0 },
    { "Guardian", AVATAR_ITEM_GUARDIAN, "players\\dave\\TakGuardian", "environ\\Tlalocguardian\\Tlalocguardian", "guardianTak", "", 0 },
    { "Tlaloc", AVATAR_ITEM_TLALOC, "players\\dave\\Tlaloc", "dave", "dave", "dave2", 0 },
    { "Lok", AVATAR_ITEM_LOK, "players\\dave\\Lok", "dave", "dave", "dave2", 0 },
    { "Dead Juju", AVATAR_ITEM_DEAD_JUJU, "players\\dave\\DeadJuju", "dave", "dave", "dave2", 0 },
    { "Jibolba", AVATAR_ITEM_JIBOLBA, "players\\dave\\Jibolba", "dave", "dave", "dave2", 0 },
};

static inline void GetPath(char* path) { strcpy(path, gDataPath.path); }

AvatarGuises::AvatarGuises(CAvatar* a)
{
    avatar = a;
    directory = 0;
    for (int i = 0; i < GUISE_COUNT; i++) {
        models[i].loaded = 0;
        models[i].model = 0;
        models[i].chains = 0;
        recent[i] = GUISE_COUNT;
    }
    current = GUISE_NONE;
}

// Gives the avatar its own model back, then deletes the others.
AvatarGuises::~AvatarGuises()
{
    if (current && models[0].model) {
        CActor__ReplaceInstance(avatar, models[0].model);
        avatar->chains = models[0].chains;
    }
    if (directory) delete[] directory;
    for (int i = 1; i < GUISE_COUNT; i++) {
        if (models[i].chains) BoneChainSet__Destroy(models[i].chains, 3);
        if (models[i].model) {
            CActor__ClearModelSlots(avatar, models[i].model);
            for (int k = 0; k < TS_THREAD_COUNT; k++) {
                if (models[i].model->threads[k]) AnimScript__DestroyThread(models[i].model, k);
            }
            AnimMixer__Destroy(models[i].model->mixer);
            RenderInstance__FreeSkeleton(models[i].model);
            MemFree(models[i].model);
        }
    }
}

extern "C" {
// Takes the model that the avatar has now as the first one, and the current directory as the one of the character.
void AvatarGuises__Init(AvatarGuises* self)
{
    LoadContext__CopyCurrentPath(&gDataPath, &self->directory);
    CAvatar* avatar = self->avatar;
    self->models[0].loaded = 1;
    self->models[0].model = avatar->ts;
    self->models[0].chains = avatar->chains;
    self->recent[0] = GUISE_NONE;
}

// Changes to a guise and loads it if it was not used before. Returns 0 if there is no model for it. The variables of the
// scripts are copied to the new model from all those that were used after it, the last one at the end.
int AvatarGuises__Change(AvatarGuises* self, int guise)
{
    if (guise != self->current) {
        if (self->current != GUISE_FISH) CAvatar__StartAnimation(self->avatar, 0x2100, 1, 1, 0, 1);
        if (!self->models[guise].loaded) AvatarGuises__Load(self, guise);
        if (!self->models[guise].model) return 0;
        int i;
        for (i = 0; self->recent[i] != guise && self->recent[i] != GUISE_COUNT; i++) {}
        for (i--; i >= 0; i--) {
            self->recent[i + 1] = self->recent[i];
            AnimScript__CopyVariablesByName(self->models[guise].model, 0, self->models[self->recent[i]].model, 0);
        }
        if (self->current == GUISE_NONE && self->avatar->mode == AVATAR_MODE_LEDGE) self->avatar->ts->scriptFlags &= ~0x200;
        self->recent[0] = guise;
        CActor__ReplaceInstance(self->avatar, self->models[guise].model);
        self->avatar->remapAnimation = kGuises[guise].remapAnimation;
        self->avatar->chains = self->models[guise].chains;
        self->current = guise;
        // The texture shows the health.
        if (self->avatar->ts->textureAnim) {
            self->avatar->ts->textureAnim->frameTime = -1;
            float share = self->avatar->health / self->avatar->maxHealth;
            TextureAnim__SetFrame(self->avatar->ts->textureAnim,
                (U16)(share * (float)((U32)self->avatar->ts->textureAnim->file->count - 1)));
        }
    }
    CAvatar__FindBones(self->avatar);
    return 1;
}

// Puts a directory in front of a file name. A name with a path of its own stays as it is.
void AvatarGuises__MakePath(char* out, const char* directory, const char* name)
{
    char* end = out;
    *end = 0;
    if (!name || !*name) return;
    if (directory && *directory) {
        const char* s = name;
        while (*s && *s != '/' && *s != '\\') s++;
        if (*s != '\\' && *s != '/') {
            for (s = directory; *s; s++) *end++ = *s;
            if (end > out && end[-1] != '/' && end[-1] != '\\') *end++ = '\\';
        }
    }
    strcpy(end, name);
}

// Loads a guise: its model and its motions. The current directory is the root meanwhile. Without the model file the guise
// counts as loaded but has no model.
void AvatarGuises__Load(AvatarGuises* self, int guise)
{
    char oldPath[256];
    self->models[guise].loaded = 1;
    GetPath(oldPath);
    LoadContext__SetBasePath(&gDataPath, "");
    char model[256] = "";
    char motion[256] = "";
    char motion2[256] = "";
    char motion3[256] = "";
    AvatarGuises__MakePath(model, self->directory, kGuises[guise].model);
    AvatarGuises__MakePath(motion, self->directory, kGuises[guise].motion);
    AvatarGuises__MakePath(motion2, self->directory, kGuises[guise].motion2);
    AvatarGuises__MakePath(motion3, self->directory, kGuises[guise].motion3);
    char path[256];
    strcpy(path, model);
    strcat(path, ".dbl");
    ModelRef* file = (ModelRef*)Model__FindLoaded(path);
    if (!file) {
        file = LoadContext__LoadModel(&gDataPath, path, 0, 0);
        if (!file) {
            LoadContext__SetBasePath(&gDataPath, oldPath);
            return;
        }
        SetModelName(file, path);
    }
    self->models[guise].model = (ts_Actor*)MemAlloc(sizeof(ts_Actor), 8);
    memset(self->models[guise].model, 0, sizeof(ts_Actor));
    Instance__InitFromModel(file, self->models[guise].model, &self->models[guise].model->actorInfo, 0);
    self->models[guise].model->modelSlots[0] = *file;
    self->models[guise].model->modelSlotState[0] = self->models[guise].model->lodData[0][0];
    self->models[guise].model->actorInfo.actor = self->avatar;
    self->models[guise].model->self = self->models[guise].model;
    if (self->models[guise].model->skeleton)
        self->models[guise].model->mixer = (AnimMixer*)AnimMixer__Create(7, self->models[guise].model->skeleton);
    else
        self->models[guise].model->mixer = 0;
    self->models[guise].chains = (BoneChainSet*)BoneChainSet__CreateFromModel(self->models[guise].model);
    if (self->models[guise].chains) BoneChainSet__LoadParams(self->models[guise].chains);
    AnimPlayer__SetRate(&self->models[guise].model->players[0], 1.0f);
    AnimPlayer__SetRate(&self->models[guise].model->players[1], 1.0f);
    LoadMotion(&gDataPath, self->models[guise].model, motion, motion2, 0xFFFF, motion3, 0xFFFF);
    LoadContext__SetBasePath(&gDataPath, oldPath);
}

// The item that brings a guise.
int AvatarGuises__GetItem(int guise) { return kGuises[guise].item; }
}
