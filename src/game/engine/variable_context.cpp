// VariableContext, a named set of console variables: it owns them and finds them by name.
#define OWNS_801C4748
#include "game/functions.h"
#include "game/variables.h"

extern "C" {
Variable* VariableContext__FindVariable(VariableContext* self, const char* name);
int VariableContext__FindVariableIndex(VariableContext* self, const char* name);
void fn_801C6544(VariableContext* self);
}

VariableContext::VariableContext(const char* name, int checkTargets) : variables(8, 8, 1)
{
    strncpy(this->name, name, sizeof(this->name) - 1);
    this->name[sizeof(this->name) - 1] = 0;
    this->checkTargets = checkTargets;
    scriptPath = 0;
    if (checkTargets) {
        targets = new Array<GP(void)>(8, 0x80);
        targets->f14 = 1;
    } else {
        Array<GP(void)>* none = new Array<GP(void)>(0, 0x80);
        none->f14 = 0;
        targets = none;
    }
}

VariableContext::VariableContext(const char* name, int checkTargets, int capacity) : variables(capacity, 8, 1)
{
    strncpy(this->name, name, sizeof(this->name) - 1);
    this->name[sizeof(this->name) - 1] = 0;
    scriptPath = 0;
    this->checkTargets = checkTargets;
    if (checkTargets) {
        targets = new Array<GP(void)>(capacity, 0x80);
        targets->f14 = 1;
    } else {
        Array<GP(void)>* none = new Array<GP(void)>(0, 0x80);
        none->f14 = 0;
        targets = none;
    }
}

VariableContext::~VariableContext()
{
    if (scriptPath) delete[] scriptPath;
    if (targets) delete targets;
}

// Keeps a copy of the path of the .var file; null or an empty text removes it.
extern "C" int VariableContext__SetScriptPath(VariableContext* self, const char* path)
{
    if (self->scriptPath) delete[] self->scriptPath;
    if (!path || !*path) {
        self->scriptPath = 0;
    } else {
        self->scriptPath = new char[strlen(path) + 1];
        if (!self->scriptPath) return 0;
        strcpy(self->scriptPath, path);
    }
    return 1;
}

// Adds a variable; 0 if the context has one of that name.
extern "C" int VariableContext__AddVariable(VariableContext* self, Variable* variable)
{
    if (VariableContext__FindVariable(self, variable->GetName())) return 0;
    int added = self->variables.Add(variable);
    fn_801C6544(self);
    return added;
}

// The console calls this for its global context.
extern "C" void fn_801C63AC(VariableContext* self) { self->variables.r->f14 = 1; }

// The variable of that name, null if there is none.
extern "C" Variable* VariableContext__FindVariable(VariableContext* self, const char* name)
{
    int i = VariableContext__FindVariableIndex(self, name);
    if (i < 0) return 0;
    return self->variables.At(i);
}

// Walks through the variables: returns number *next and advances it, null at the end.
extern "C" Variable* VariableContext__NextVariable(VariableContext* self, int* next)
{
    if (*next >= self->variables.r->count) return 0;
    int i = *next;
    *next = i + 1;
    return self->variables.At(i);
}

// Index of the variable of that name, ignoring case, or -1.
extern "C" int VariableContext__FindVariableIndex(VariableContext* self, const char* name)
{
    for (int i = 0; i < self->variables.Count(); i++)
        if (!strcasecmp(self->variables.At(i)->GetName(), name)) return i;
    return -1;
}

// Called after a variable was added; empty.
extern "C" void fn_801C6544(VariableContext* self) {}

// Records the address of a value. The global context records each address only once. The name is not used.
extern "C" void VariableContext__AddTarget(VariableContext* self, void* target, const char* name)
{
    if (self->checkTargets) {
        for (int i = 0; i < self->targets->Count(); i++)
            if (target == self->targets->At(i)) return;
    }
    struct { GP(void) target; } entry;    // the original adds a copy
    entry.target = target;
    self->targets->Add(entry.target);
}

// Address of value i, null if there is none.
extern "C" void* VariableContext__GetTarget(VariableContext* self, unsigned i)
{
    if (i >= self->targets->count) return 0;
    return self->targets->At(i);
}
