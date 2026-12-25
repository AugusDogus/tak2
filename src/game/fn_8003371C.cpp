extern "C" {
extern char* gWorld;
const char* fn_8003389C(void*, const char*);   // pick a variant from a sound group
int fn_8006D5D8(void*, const char*, int);      // play sound
}

// Play the named sound, or a variant chosen by the group of that name.
extern "C" void fn_8003371C(void* bank, const char* name, int flag) {
    const char* v = fn_8003389C(bank, name);
    if (v) fn_8006D5D8(gWorld, v, flag);
    else fn_8006D5D8(gWorld, name, flag);
}
