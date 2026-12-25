// Loaded objects in the registry of the database, found again by the name of their file.
#include "game/functions.h"
#include "game/files.h"
#include "game/model.h"

S32 gLevelLoading = 1;          // 1 while a level or a cutscene is loaded or removed, never read

extern "C" {
// Those of the register functions that are declared int return nothing.
int Model__Register(Model* model, const char* name) { Database__RegisterRecordByPath(model, kObjectModel, name); }

Model* Model__FindRegistered(const char* name) { return (Model*)Database__FindRecordByPath(kObjectModel, name); }

int LodSet__Register(LodSet* lods, const char* name) { Database__RegisterRecordByPath(lods, kObjectLodSet, name); }

LodSet* LodSet__FindRegistered(const char* name) { return (LodSet*)Database__FindRecordByPath(kObjectLodSet, name); }

void AnimScript__RegisterCode(char* code, const char* name) { Database__RegisterRecordByPath(code, kObjectAnimScript, name); }

char* AnimScript__FindCode(const char* name) { return (char*)Database__FindRecordByPath(kObjectAnimScript, name); }

int File__Register(File* file, const char* name) { Database__RegisterRecordByPath(file, kObjectFile, name); }

File* File__FindRegistered(const char* name) { return (File*)Database__FindRecordByPath(kObjectFile, name); }

void CompressedBlock__Register(CompressedBlock* block, const char* name) {
    Database__RegisterRecordByPath(block, kObjectCompressedBlock, name);
}

CompressedBlock* CompressedBlock__FindRegistered(const char* name) {
    return (CompressedBlock*)Database__FindRecordByPath(kObjectCompressedBlock, name);
}

// Takes all compressed blocks out of the registry.
void CompressedBlock__UnregisterAll() {
    for (void* block = Database__FirstObject(kObjectCompressedBlock); block; block = Database__NextObject()) Database__UnregisterObject(block);
}

// Registers the model or the set of levels of detail that a file gave.
int ModelRef__Register(ModelRef* ref, const char* name) {
    int result;
    if (!ref->model) result = LodSet__Register(ref->lods, name);
    else result = Model__Register(ref->model, name);
    return result;
}

// Registered model or set of levels of detail, 0 when there is neither. The result is valid until the next call.
ModelRef* Model__FindLoaded(const char* name) {
    static ModelRef found;
    found.model = Model__FindRegistered(name);
    if (found.model) found.lods = 0;
    else found.lods = LodSet__FindRegistered(name);
    if (found.model || found.lods) return &found;
    return 0;
}
}
