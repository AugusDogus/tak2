#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800385A8(char*);
int fn_80035ED8(char*, float);
int fn_800368D8(char*, float);
int fn_80036D00(char*, float);
int fn_80037118(char*, float);
int fn_800372CC(char*, float);
int fn_80037550(char*, float);
int fn_80037998(char*, float);
int fn_80037A74(char*, float);
int fn_80037B30(char*, float);
int fn_80037CC0(char*, float);
int fn_80037F38(char*, float);
int fn_8003804C(char*, float);
int fn_8003815C(char*, float);
}

static inline bool Updated(char* c) {
    bool r = true;
    if (!(F(unsigned, c, 0x130) & 0x400)) r = false;
    return r;
}

// Update a command for this frame (parent first, once per frame via flag 0x400); on failure
// skip to the next command.
extern "C" int fn_80035CD0(char* p, float dt) {
    char* parent = F(char*, p, 0x14);
    if (parent) {
        if (!Updated(parent)) fn_80035CD0(parent, dt);
    }
    F(unsigned, p, 0x130) |= 0x400;
    int ok;
    switch (F(int, p, 0x18)) {
    case 2: ok = fn_80035ED8(p, dt); break;
    case 3: ok = fn_800368D8(p, dt); break;
    case 4: ok = fn_80036D00(p, dt); break;
    case 5: ok = fn_80037118(p, dt); break;
    case 6: ok = fn_800372CC(p, dt); break;
    case 7: ok = fn_80037550(p, dt); break;
    case 8: ok = fn_80037998(p, dt); break;
    case 9: ok = fn_80037A74(p, dt); break;
    case 10: ok = fn_80037B30(p, dt); break;
    case 12: ok = fn_80037CC0(p, dt); break;
    case 11: ok = fn_80037F38(p, dt); break;
    case 13: ok = fn_8003804C(p, dt); break;
    case 14: ok = fn_8003815C(p, dt); break;
    default: return 0;
    }
    if (!ok) fn_800385A8(p);
    return ok;
}
