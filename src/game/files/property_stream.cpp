// The reader of the level settings (Worlds\NAME\NAME.env). The file holds the values without their names, in the order in
// which the game asks for them, so the section and key names that the callers give are ignored.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/files.h"
#include "game/simple.h"

PropertyStream::PropertyStream() {
    cursor = 0;
    start = 0;
    passDone = 0;
    restart = 0;
}

PropertyStream gAttrReader;

// kNoIntSetting as a constant, which no code uses. Its owner is a guess: it lies between those of zlib and of the matrices.
extern const S32 kMissingInt;
const S32 kMissingInt = 0x7FFFFFFF;

extern "C" {

int PropertyStream__Open(PropertyStream* self, const char* world) { return World__LoadEnv(self, world); }

// Called when the first pass over the actors has read their settings.
void PropertyStream__OnActorsCreated(PropertyStream* self) {}

// Closes the file. No actor may read its settings after that.
void PropertyStream__Close(PropertyStream* self, const char* world) {
    self->cursor = 0;
    for (ActorListNode* node = gActorMgr->all.Next(0); node; node = gActorMgr->all.Next(node)) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Simple)) CSimple__ClearAttributes((CSimple*)actor);
    }
}

// Reads from a block of settings in memory; 0 ends that.
void PropertyStream__SetData(PropertyStream* self, char* data) {
    self->cursor = data;
    self->restart = 1;
    self->passDone = 0;
}

// The type name of the first object, or 0.
char* PropertyStream__ReadFirstEnvName(PropertyStream* self) {
    if (self->cursor) return PropertyStream__ReadEnvName(self);
    return 0;
}

// The type name of the next object, 0 at the end of the file.
char* PropertyStream__ReadEnvName(PropertyStream* self) {
    if (!self->cursor) return 0;
    char* name = Attr__ReadString(self, "env_name", "env_name");
    if (strcmp(name, "<end>") == 0) return 0;
    return name;
}

void PropertyStream__SetHasAttributes(PropertyStream* self, CSimple* actor) {
    int open = 1;
    if (!self->cursor) open = 0;
    actor->hasAttributes = open;
}

// The next three do nothing: values are read in order, so there is no object or section to look up.
void PropertyStream__SetArgs(PropertyStream* self, int arg0, int arg1) {}

void PropertyStream__OnRead(PropertyStream* self) {}

void AttribReader_BeginSection(PropertyStream* self, const char* section) {}

int Attr__ReadInt(PropertyStream* self, const char* key, const char* otherKey) {
    S32* p = (S32*)self->cursor;
    if (p) {
        int value = *p;
        self->cursor = (char*)(p + 1);
        return value;
    }
    return kNoIntSetting;
}

float Attr__ReadFloat(PropertyStream* self, const char* key, const char* otherKey) {
    F32* p = (F32*)self->cursor;
    if (p) {
        float value = *p;
        self->cursor = (char*)(p + 1);
        return value;
    }
    return kNoSetting;
}

// The linker dropped the function here, only its constant and a static word are left. The body is a guess, but for the string "true".
int Attr__Dropped1(PropertyStream* self, const char* key, const char* otherKey) {
    static int missing;             // how often there was no value
    char* text = Attr__ReadString(self, key, otherKey);
    if (!text) missing++;
    return text && strcasecmp(text, "true") == 0;
}

// The text stays in the file. An empty one is stored as a zero word and gives 0.
char* Attr__ReadString(PropertyStream* self, const char* key, const char* otherKey) {
    char* text = self->cursor;
    if (text) {
        if (!*(S32*)text) {
            self->cursor = text + 4;
            return 0;
        }
        int length = strlen(text);
        self->cursor = self->cursor + ((length + 4) & ~3);
        return text;
    }
    return 0;
}

Vec3f* PropertyStream__ReadVector(PropertyStream* self, const char* key, const char* otherKey) {
    static Vec3f noVector(kNoSetting, kNoSetting, kNoSetting);
    Vec3f* p = (Vec3f*)self->cursor;
    if (p) {
        self->cursor = (char*)(p + 1);
        return p;
    }
    return &noVector;
}

// The name of the model instance that belongs to the object.
char* PropertyStream__ReadInstanceName(PropertyStream* self) {
    if (self->cursor) return Attr__ReadString(self, "instance_name", "instance_name");
    return 0;
}

// Opens the settings of a world; 0 if there is no such file.
int World__LoadEnv(PropertyStream* self, const char* world) {
    char path[200];
    sprintf(path, "Worlds\\%s\\%s.env", world, world);
    DatabaseFile* file = dblLoad(path, 0, 0);
    if (file) {
        char* data = dblFindSection(kChunkLevelSettings, "1000", file, 0) + 0x10;
        self->cursor = data;
        self->start = data;
    }
    return file != 0;
}
}
