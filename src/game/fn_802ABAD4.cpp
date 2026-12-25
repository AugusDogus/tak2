extern "C" { void Script__PushVariable(void* a, void* b, int); int ts_PopInt(void* a, void* b); }
extern "C" int ts_GetVarInt(void* a, void* b, int pa5) { Script__PushVariable(a, b, pa5); return ts_PopInt(a, b); }
