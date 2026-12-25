// Loaded objects in the registry of the database, found again by the name of their file.
#define OWNS_801BD470
#include "game/functions.h"
#include "game/files.h"
#include "game/model.h"

enum { kObjectAnimScript = 0xF };   // DatabaseObjectEntry::kind of the code of an animation script

extern "C" {
// Those of the register functions that are declared int return nothing.
int fn_801C0190(Model* model, const char* name) { Database__RegisterRecordByPath(model, kObjectModel, (int)name); }

Model* fn_801C01B8(const char* name) { return (Model*)Database__FindRecordByPath(kObjectModel, (void*)name); }

int fn_801C01E0(LodSet* lods, const char* name) { Database__RegisterRecordByPath(lods, kObjectLodSet, (int)name); }

LodSet* fn_801C0208(const char* name) { return (LodSet*)Database__FindRecordByPath(kObjectLodSet, (void*)name); }

void fn_801C0230(char* code, const char* name) { Database__RegisterRecordByPath(code, kObjectAnimScript, (int)name); }

char* fn_801C0258(const char* name) { return (char*)Database__FindRecordByPath(kObjectAnimScript, (void*)name); }

int fn_801C0280(File* file, const char* name) { Database__RegisterRecordByPath(file, kObjectFile, (int)name); }

File* fn_801C02A8(const char* name) { return (File*)Database__FindRecordByPath(kObjectFile, (void*)name); }

void fn_801C02D0(CompressedBlock* block, const char* name) {
    Database__RegisterRecordByPath(block, kObjectCompressedBlock, (int)name);
}

CompressedBlock* fn_801C02F8(const char* name) {
    return (CompressedBlock*)Database__FindRecordByPath(kObjectCompressedBlock, (void*)name);
}

// Takes all compressed blocks out of the registry.
void fn_801C0320() {
    for (void* block = fn_8027342C(kObjectCompressedBlock); block; block = fn_8027345C()) Database__UnloadType(block);
}

// Registers the model or the set of levels of detail that a file gave.
int fn_801C035C(ModelRef* ref, const char* name) {
    int result;
    if (!ref->model) result = fn_801C01E0(ref->lods, name);
    else result = fn_801C0190(ref->model, name);
    return result;
}

// Registered model or set of levels of detail, 0 when there is neither. The result is valid until the next call.
ModelRef* Model__FindLoaded(const char* name) {
    lbl_80405F74.model = fn_801C01B8(name);
    if (lbl_80405F74.model) lbl_80405F74.lods = 0;
    else lbl_80405F74.lods = fn_801C0208(name);
    if (lbl_80405F74.model || lbl_80405F74.lods) return &lbl_80405F74;
    return 0;
}
}
