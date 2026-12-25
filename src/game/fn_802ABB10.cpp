extern "C" { void Script__PushVariable(void* a, void* b, int); float ts_PopFloat(void* a, void* b); }
extern "C" float ScriptGetVariableFloat(void* a, void* b, int pa5) { Script__PushVariable(a, b, pa5); return ts_PopFloat(a, b); }
