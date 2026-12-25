# Dolphin SDK, OS core: startup, alarms, arena, audio system, caches, contexts. Flags as in dolphin_base.py.
cflags_sdk = [
    "-O4,p", "-inline auto", "-char unsigned", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "os_1",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/os/__ppc_eabi_init.c"),
            Object(Matching, "dolphin/os/OS.c"),
            Object(Matching, "dolphin/os/OSAlarm.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(Matching, "dolphin/os/OSContext.c"),
        ],
    },
]
