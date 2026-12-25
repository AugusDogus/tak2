// Loaded objects in the registry of the database, found again by the name of their file.
#define OWNS_801BD470
#include "game/functions.h"
#include "game/files.h"
#include "game/model.h"

enum { kObjectAnimScript = 0xF };   // DatabaseObjectEntry::kind of the code of an animation script

extern "C" {
// Those of the register functions that are declared int return nothing.
int Model__Register(Model* model, const char* name) { Database__RegisterRecordByPath(model, kObjectModel, (int)name); }

Model* Model__FindRegistered(const char* name) { return (Model*)Database__FindRecordByPath(kObjectModel, (void*)name); }

int LodSet__Register(LodSet* lods, const char* name) { Database__RegisterRecordByPath(lods, kObjectLodSet, (int)name); }

LodSet* LodSet__FindRegistered(const char* name) { return (LodSet*)Database__FindRecordByPath(kObjectLodSet, (void*)name); }

void AnimScript__RegisterCode(char* code, const char* name) { Database__RegisterRecordByPath(code, kObjectAnimScript, (int)name); }

char* AnimScript__FindCode(const char* name) { return (char*)Database__FindRecordByPath(kObjectAnimScript, (void*)name); }

int File__Register(File* file, const char* name) { Database__RegisterRecordByPath(file, kObjectFile, (int)name); }

File* File__FindRegistered(const char* name) { return (File*)Database__FindRecordByPath(kObjectFile, (void*)name); }

void CompressedBlock__Register(CompressedBlock* block, const char* name) {
    Database__RegisterRecordByPath(block, kObjectCompressedBlock, (int)name);
}

CompressedBlock* CompressedBlock__FindRegistered(const char* name) {
    return (CompressedBlock*)Database__FindRecordByPath(kObjectCompressedBlock, (void*)name);
}

// Takes all compressed blocks out of the registry.
void CompressedBlock__UnregisterAll() {
    for (void* block = Database__FirstObject(kObjectCompressedBlock); block; block = Database__NextObject()) Database__UnloadType(block);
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
    lbl_80405F74.model = Model__FindRegistered(name);
    if (lbl_80405F74.model) lbl_80405F74.lods = 0;
    else lbl_80405F74.lods = LodSet__FindRegistered(name);
    if (lbl_80405F74.model || lbl_80405F74.lods) return &lbl_80405F74;
    return 0;
}
}
